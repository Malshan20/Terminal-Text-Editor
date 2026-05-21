#pragma once
#include <vector>
#include <string>
#include <fstream>

enum class ActionType { INSERT_CHAR, DELETE_CHAR, INSERT_NEWLINE, DELETE_NEWLINE };

struct Action {
    ActionType type;
    int cx, cy;
    char c;
};

class Buffer {
public:
    std::vector<std::string> rows;
    std::vector<Action> undo_stack;
    std::vector<Action> redo_stack;

    Buffer() { rows.emplace_back(""); }

    void insertChar(int cx, int cy, char c, bool record = true) {
        if (cy >= (int)rows.size()) return;
        rows[cy].insert(rows[cy].begin() + cx, c);
        if (record) {
            undo_stack.push_back({ActionType::INSERT_CHAR, cx, cy, c});
            redo_stack.clear();
        }
    }

    char deleteChar(int cx, int cy, bool record = true) {
        if (cy >= (int)rows.size() || cx >= (int)rows[cy].length()) return '\0';
        char c = rows[cy][cx];
        rows[cy].erase(rows[cy].begin() + cx);
        if (record) {
            undo_stack.push_back({ActionType::DELETE_CHAR, cx, cy, c});
            redo_stack.clear();
        }
        return c;
    }

    void insertNewline(int cx, int cy, bool record = true) {
        std::string remainder = rows[cy].substr(cx);
        rows[cy] = rows[cy].substr(0, cx);
        rows.insert(rows.begin() + cy + 1, remainder);
        if (record) {
            undo_stack.push_back({ActionType::INSERT_NEWLINE, cx, cy, '\n'});
            redo_stack.clear();
        }
    }

    void deleteNewline(int cy, bool record = true) {
        if (cy == 0) return;
        int cx = rows[cy - 1].length();
        rows[cy - 1] += rows[cy];
        rows.erase(rows.begin() + cy);
        if (record) {
            undo_stack.push_back({ActionType::DELETE_NEWLINE, cx, cy, '\n'});
            redo_stack.clear();
        }
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return false;
        rows.clear();
        std::string line;
        while (std::getline(file, line)) {
            rows.push_back(line);
        }
        if (rows.empty()) rows.emplace_back("");
        return true;
    }

    bool saveToFile(const std::string& filename) {
        std::ofstream file(filename);
        if (!file.is_open()) return false;
        for (const auto& row : rows) {
            file << row << "\n";
        }
        return true;
    }
};