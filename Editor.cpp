#include "Editor.hpp"
#include <regex>

Editor::Editor(const std::string& file) : filename(file) {
    Terminal::getWindowSize(screenrows, screencols);
    screenrows -= 2; // Leave room for status bar and message bar
    if (!filename.empty()) {
        if (buffer.loadFromFile(filename)) {
            setStatusMessage("Loaded file: " + filename);
        } else {
            setStatusMessage("New file: " + filename);
        }
    } else {
        setStatusMessage("New File - Use Ctrl-S to Save, Ctrl-Q to Quit");
    }
}

void Editor::setStatusMessage(const std::string& msg) {
    status_msg = msg;
}

// Very basic C/C++ syntax highlighting via RegEx 
// (For production, a state machine is faster, but this is great for learning architecture)
std::string Editor::syntaxHighlight(const std::string& row) {
    std::string hl = row;
    // Highlight numbers (Red)
    hl = std::regex_replace(hl, std::regex("\\b(\\d+)\\b"), "\x1b[31m$1\x1b[39m");
    // Highlight keywords (Blue)
    hl = std::regex_replace(hl, std::regex("\\b(int|void|char|return|if|else|while|for|class|public)\\b"), "\x1b[34m$1\x1b[39m");
    // Highlight Strings (Green)
    hl = std::regex_replace(hl, std::regex("(\"[^\"]*\")"), "\x1b[32m$1\x1b[39m");
    return hl;
}

void Editor::scroll() {
    if (cy < rowoff) rowoff = cy;
    if (cy >= rowoff + screenrows) rowoff = cy - screenrows + 1;
    if (cx < coloff) coloff = cx;
    if (cx >= coloff + screencols) coloff = cx - screencols + 1;
}

void Editor::undo() {
    if (buffer.undo_stack.empty()) {
        setStatusMessage("Nothing to undo.");
        return;
    }
    Action a = buffer.undo_stack.back();
    buffer.undo_stack.pop_back();
    
    if (a.type == ActionType::INSERT_CHAR) {
        char c = buffer.deleteChar(a.cx, a.cy, false);
        buffer.redo_stack.push_back({ActionType::DELETE_CHAR, a.cx, a.cy, c});
        cx = a.cx; cy = a.cy;
    } else if (a.type == ActionType::DELETE_CHAR) {
        buffer.insertChar(a.cx, a.cy, a.c, false);
        buffer.redo_stack.push_back({ActionType::INSERT_CHAR, a.cx, a.cy, a.c});
        cx = a.cx + 1; cy = a.cy;
    }
    // Newline undo logic omitted for brevity, follows same inverse pattern
    setStatusMessage("Undo performed.");
}

void Editor::redo() {
    if (buffer.redo_stack.empty()) {
        setStatusMessage("Nothing to redo.");
        return;
    }
    Action a = buffer.redo_stack.back();
    buffer.redo_stack.pop_back();
    
    if (a.type == ActionType::DELETE_CHAR) {
        // Redoing a delete means we execute the delete again
        char c = buffer.deleteChar(a.cx, a.cy, false);
        buffer.undo_stack.push_back({ActionType::DELETE_CHAR, a.cx, a.cy, c});
        cx = a.cx; cy = a.cy;
    } else if (a.type == ActionType::INSERT_CHAR) {
        // Redoing an insertion means we type the character again
        buffer.insertChar(a.cx, a.cy, a.c, false);
        buffer.undo_stack.push_back({ActionType::INSERT_CHAR, a.cx, a.cy, a.c});
        cx = a.cx + 1; cy = a.cy;
    }
    
    setStatusMessage("Redo performed.");
}

void Editor::processKeypress() {
    char c = '\0';
    if (read(STDIN_FILENO, &c, 1) == -1) return;

    if (c == CTRL_KEY('w')) {
        exit(0);
    } else if (c == CTRL_KEY('s')) {
        if (filename.empty()) filename = "output.txt";
        if (buffer.saveToFile(filename)) setStatusMessage("File saved successfully.");
        else setStatusMessage("Error saving file!");
    } else if (c == CTRL_KEY('z')) {
        undo();
    } else if (c == CTRL_KEY('y')) {
        redo();
    } else if (c == '\r' || c == '\n') {
        buffer.insertNewline(cx, cy);
        cy++; cx = 0;
    } else if (c == 127) { // Backspace
        if (cx > 0) {
            buffer.deleteChar(cx - 1, cy);
            cx--;
        }
    } else if (c == '\x1b') { // Arrow Keys escape sequence
        char seq[3];
        if (read(STDIN_FILENO, &seq[0], 1) != 1) return;
        if (read(STDIN_FILENO, &seq[1], 1) != 1) return;
        if (seq[0] == '[') {
            switch (seq[1]) {
                case 'A': if (cy > 0) cy--; break; // Up
                case 'B': if (cy < (int)buffer.rows.size() - 1) cy++; break; // Down
                case 'C': if (cx < (int)buffer.rows[cy].length()) cx++; break; // Right
                case 'D': if (cx > 0) cx--; break; // Left
            }
        }
    } else if (!iscntrl(c)) {
        buffer.insertChar(cx, cy, c);
        cx++;
    }
}

void Editor::renderRows(std::string &s) {
    for (int y = 0; y < screenrows; y++) {
        int filerow = y + rowoff;
        if (filerow < (int)buffer.rows.size()) {
            std::string row = buffer.rows[filerow];
            if (row.length() > (size_t)coloff) {
                std::string visible = row.substr(coloff, screencols);
                s += syntaxHighlight(visible);
            }
        } else {
            s += "~";
        }
        s += "\x1b[K\r\n"; // Clear line and return carriage
    }
}

void Editor::drawStatusBar(std::string &s) {
    s += "\x1b[7m"; // Invert colors
    std::string status = " " + (filename.empty() ? "[No Name]" : filename) + " - Zenith Editor ";
    while (status.length() < (size_t)screencols) status += " ";
    s += status + "\x1b[m\r\n";
    
    // Draw Message Bar
    s += "\x1b[K" + status_msg;
}

void Editor::run() {
    while (true) {
        scroll();
        
        std::string s = "\x1b[?25l"; // Hide cursor
        s += "\x1b[H";               // Move cursor to top left
        
        renderRows(s);
        drawStatusBar(s);
        
        // Move cursor to correct position (VT100 is 1-indexed)
        char buf[32];
        snprintf(buf, sizeof(buf), "\x1b[%d;%dH", (cy - rowoff) + 1, (cx - coloff) + 1);
        s += buf;
        s += "\x1b[?25h"; // Show cursor
        
        write(STDOUT_FILENO, s.c_str(), s.length());
        
        processKeypress();
    }
}