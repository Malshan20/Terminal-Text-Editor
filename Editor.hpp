#pragma once
#include "Terminal.hpp"
#include "Buffer.hpp"
#include <string>

// Key maps for Control combinations
#define CTRL_KEY(k) ((k) & 0x1f)

class Editor {
private:
    Terminal term;
    Buffer buffer;
    int cx = 0, cy = 0;       // Cursor position
    int rowoff = 0, coloff = 0; // Scroll offsets
    int screenrows, screencols;
    std::string filename;
    std::string status_msg;

    void processKeypress();
    void scroll();
    void renderRows(std::string &screenBuffer);
    void drawStatusBar(std::string &screenBuffer);
    std::string syntaxHighlight(const std::string& row);
    
    void undo();
    void redo();

public:
    Editor(const std::string& file = "");
    void run();
    void setStatusMessage(const std::string& msg);
};