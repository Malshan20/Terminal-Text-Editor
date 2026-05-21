#pragma once
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <cstdlib>
#include <cstdio>
#include <iostream>

class Terminal {
private:
    termios orig_termios;

public:
    Terminal() {
        tcgetattr(STDIN_FILENO, &orig_termios);
        termios raw = orig_termios;
        
        // Disable ECHO, Canonical mode, SIGINT/SIGTSTP, and Ctrl-V
        raw.c_lflag &= ~(ECHO | ICANON | ISIG | IEXTEN);
        // Disable Ctrl-S/Ctrl-Q software flow control
        raw.c_iflag &= ~(IXON | ICRNL | BRKINT | INPCK | ISTRIP);
        // Disable output processing (like \n to \r\n translation)
        raw.c_oflag &= ~(OPOST);
        raw.c_cflag |= (CS8);
        raw.c_cc[VMIN] = 0;
        raw.c_cc[VTIME] = 1; // 100ms timeout
        
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    }

    ~Terminal() {
        // Restore original terminal settings on exit
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
        std::cout << "\x1b[2J\x1b[H"; // Clear screen on exit
    }

    static bool getWindowSize(int &rows, int &cols) {
        struct winsize ws;
        if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_col == 0) {
            return false;
        }
        cols = ws.ws_col;
        rows = ws.ws_row;
        return true;
    }
};