abs
clear
#include "Editor.hpp"
what to type
.



int main(int argc, char *argv[]) {
    std::string filename = "";
    if (argc >= 2) {
        filename = argv[1];
    }
    
    Editor editor(filename);
    editor.run();
    
    return 0;
}
