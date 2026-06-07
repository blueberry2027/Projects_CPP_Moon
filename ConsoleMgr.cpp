#include "ConsoleMgr.h"

HANDLE ConsoleMgr::hOut = GetStdHandle(STD_OUTPUT_HANDLE);
HANDLE ConsoleMgr::hIn  = GetStdHandle(STD_INPUT_HANDLE);

void ConsoleMgr::init() {
    // 设置窗口标题
    setTitle("Snake Game - 贪吃蛇");

    // 调整窗口大小
    resizeWindow(50, 26);

    // 隐藏光标
    hideCursor();

    // 禁用快速编辑模式（防止鼠标点击阻塞程序）
    DWORD mode = 0;
    if (GetConsoleMode(hIn, &mode)) {
        mode &= ~ENABLE_QUICK_EDIT_MODE;
        mode &= ~ENABLE_MOUSE_INPUT;
        SetConsoleMode(hIn, mode);
    }
}

void ConsoleMgr::gotoxy(int x, int y) {
    COORD coord;
    coord.X = static_cast<SHORT>(x);
    coord.Y = static_cast<SHORT>(y);
    SetConsoleCursorPosition(hOut, coord);
}

void ConsoleMgr::hideCursor() {
    CONSOLE_CURSOR_INFO cci;
    if (GetConsoleCursorInfo(hOut, &cci)) {
        cci.bVisible = FALSE;
        SetConsoleCursorInfo(hOut, &cci);
    }
}

void ConsoleMgr::showCursor() {
    CONSOLE_CURSOR_INFO cci;
    if (GetConsoleCursorInfo(hOut, &cci)) {
        cci.bVisible = TRUE;
        SetConsoleCursorInfo(hOut, &cci);
    }
}

void ConsoleMgr::setColor(int color) {
    SetConsoleTextAttribute(hOut, static_cast<WORD>(color));
}

void ConsoleMgr::setTitle(const std::string& title) {
    SetConsoleTitleA(title.c_str());
}

void ConsoleMgr::resizeWindow(int width, int height) {
    // 设置缓冲区大小
    COORD bufferSize;
    bufferSize.X = static_cast<SHORT>(width);
    bufferSize.Y = static_cast<SHORT>(height);
    SetConsoleScreenBufferSize(hOut, bufferSize);

    // 设置窗口大小
    SMALL_RECT windowRect;
    windowRect.Left = 0;
    windowRect.Top = 0;
    windowRect.Right = static_cast<SHORT>(width - 1);
    windowRect.Bottom = static_cast<SHORT>(height - 1);
    SetConsoleWindowInfo(hOut, TRUE, &windowRect);
}

void ConsoleMgr::clearScreen() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(hOut, &csbi))
        return;

    DWORD written;
    DWORD cells = csbi.dwSize.X * csbi.dwSize.Y;
    COORD origin = {0, 0};
    FillConsoleOutputCharacterA(hOut, ' ', cells, origin, &written);
    FillConsoleOutputAttribute(hOut, csbi.wAttributes, cells, origin, &written);
    gotoxy(0, 0);
}

int ConsoleMgr::getWidth() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(hOut, &csbi))
        return csbi.srWindow.Right - csbi.srWindow.Left + 1;
    return 80;
}

int ConsoleMgr::getHeight() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(hOut, &csbi))
        return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    return 25;
}
