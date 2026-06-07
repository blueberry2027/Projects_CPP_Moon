#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include "Utils.h"
#include "Snake.h"
#include "FoodMgr.h"

// ============================================================
// 游戏引擎模块 - 主循环、状态机、得分、协调
// ============================================================

class GameEngine {
public:
    GameEngine();
    ~GameEngine();

    // 主入口
    void run();

private:
    Snake* snake;
    FoodMgr* foodMgr;

    GameState state;
    int score;
    int speedMs;           // 当前帧延时（毫秒）

    // 常量
    static const int AREA_WIDTH  = 40;   // 游戏区宽度（不包括墙壁）
    static const int AREA_HEIGHT = 20;   // 游戏区高度
    static const int WALL_CHAR   = '#';  // 墙壁字符
    static const int INIT_SPEED  = 150;  // 初始速度（ms）
    static const int SCORE_PER_FOOD = 10;

    // 墙壁起始坐标（屏幕坐标）
    // 墙壁左上角 (0,2)，游戏区 (1,2) ~ (AREA_WIDTH, AREA_HEIGHT+1)
    // 得分显示在 (0,0)
    static const int WALL_OFFSET_X = 0;
    static const int WALL_OFFSET_Y = 2;

    // 初始化
    void init();

    // 游戏循环
    void gameLoop();

    // 各状态处理
    void handleTitle();
    void handlePlaying();
    void handleGameOver();
    void handleVictory();

    // 帧子步骤
    void processInput();
    void update();
    void checkCollisions();
    void render();

    // 辅助绘制
    void drawWalls();
    void eraseWalls();
    void drawUI();
    void drawScore();
    void drawTitleScreen();
    void drawGameOverScreen();
    void drawVictoryScreen();

    // 速度控制
    void updateSpeed();
    void sleep();

    // 墙壁碰撞 + 穿墙
    Pos wrapAround(const Pos& p) const;
};

#endif // GAMEENGINE_H
