#include "utils.h"
#include <iostream>
#if defined(_WIN32)
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

void clearConsole() {
#if defined(_WIN32)
    system("cls");
#else
    // ANSI escape to clear screen
    std::cout << "\x1B[2J\x1B[H";
#endif
}

char getInputChar() {
#if defined(_WIN32)
    int c = _getch();
    return static_cast<char>(c);
#else
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    char c = 0;
    if (read(STDIN_FILENO, &c, 1) < 0) c = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return c;
#endif
}
