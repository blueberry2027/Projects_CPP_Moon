#ifndef CONSOLEMGR_H
#define CONSOLEMGR_H

#include <string>
#include <windows.h>

// ============================================================
// 控制台管理模块 - 封装 Windows 控制台 API
// ============================================================

class ConsoleMgr {
public:
    // 初始化控制台设置（窗口大小、标题、光标、快速编辑模式）
    static void init();

    // 移动光标到指定位置（0-based）
    static void gotoxy(int x, int y);

    // 显示/隐藏光标
    static void hideCursor();
    static void showCursor();

    // 设置文字颜色（0-15）
    static void setColor(int color);

    // 设置控制台标题
    static void setTitle(const std::string& title);

    // 调整窗口与缓冲区大小
    static void resizeWindow(int width, int height);

    // 清屏（填充空格）
    static void clearScreen();

    // 获取控制台尺寸
    static int getWidth();
    static int getHeight();

private:
    static HANDLE hOut;
    static HANDLE hIn;
};

#endif // CONSOLEMGR_H
