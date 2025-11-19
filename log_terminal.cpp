#include <iostream>
#include <fstream>
#include <termios.h>
#include <unistd.h>

void setRawMode(bool enable) {
    static struct termios oldt, newt;

    if (enable) {
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    } else {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    }
}

int main() {
    std::ofstream log("log.txt", std::ios::app);
    if (!log.is_open()) {
        std::cout << "Failed to open log file.\n";
        return 1;
    }

    std::cout << "Type keys (press ESC to exit):\n";

    setRawMode(true);

    while (true) {
        char c;
        ssize_t n = read(STDIN_FILENO, &c, 1);

        if (n > 0) {
            if (c == 27) { // ESC
                std::cout << "\nExiting...\n";
                break;
            }

            std::cout << c;
            log << c;
            log.flush();
        }
    }

    setRawMode(false);
    log.close();
    return 0;
}
