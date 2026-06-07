#include "GameEngine.h"
#include "ConsoleMgr.h"

int main() {
    // 初始化控制台
    ConsoleMgr::init();

    // 创建并运行游戏引擎
    GameEngine engine;
    engine.run();

    // 恢复光标后退出
    ConsoleMgr::showCursor();
    ConsoleMgr::gotoxy(0, 0);
    return 0;
}
