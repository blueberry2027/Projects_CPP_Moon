#include "GameEngine.h"
#include "ConsoleMgr.h"
#include <iostream>
#include <conio.h>

// ============================================================
// 游戏引擎实现
// ============================================================

GameEngine::GameEngine()
    : snake(nullptr)
    , foodMgr(nullptr)
    , state(GameState::Title)
    , score(0)
    , speedMs(150)
{
}

GameEngine::~GameEngine() {
    delete snake;
    delete foodMgr;
}

// ============================================================
// 主入口
// ============================================================

void GameEngine::run() {
    init();                         // state = Title, walls/snake/food drawn

    // 首次启动：显示标题 → 等待按键 → 进入游戏
    handleTitle();                  // after: Playing/GameOver/Victory

    // 游戏结束 / 胜利循环（每次重玩后回到这里）
    while (state != GameState::Title) {
        if (state == GameState::GameOver)
            handleGameOver();
        else if (state == GameState::Victory)
            handleVictory();
    }
}

// ============================================================
// 初始化
// ============================================================

void GameEngine::init() {
    ConsoleMgr::clearScreen();

    // 计算蛇的初始位置（游戏区中央）
    int startX = AREA_WIDTH / 2;
    int startY = AREA_HEIGHT / 2;

    delete snake;
    delete foodMgr;
    snake  = new Snake(startX, startY);
    foodMgr = new FoodMgr(AREA_WIDTH, AREA_HEIGHT);

    score = 0;
    updateSpeed();

    // 绘制画面
    drawWalls();
    drawUI();
    drawScore();
    snake->render();
    foodMgr->generate(*snake);
    foodMgr->render();

    state = GameState::Title;
}

// ============================================================
// 画面绘制
// ============================================================

void GameEngine::drawWalls() {
    ConsoleMgr::setColor(15);

    for (int x = 0; x <= AREA_WIDTH + 1; ++x) {
        ConsoleMgr::gotoxy(WALL_OFFSET_X + x, WALL_OFFSET_Y);
        std::cout << '#';
        ConsoleMgr::gotoxy(WALL_OFFSET_X + x, WALL_OFFSET_Y + AREA_HEIGHT + 1);
        std::cout << '#';
    }
    for (int y = 1; y <= AREA_HEIGHT; ++y) {
        ConsoleMgr::gotoxy(WALL_OFFSET_X, WALL_OFFSET_Y + y);
        std::cout << '#';
        ConsoleMgr::gotoxy(WALL_OFFSET_X + AREA_WIDTH + 1, WALL_OFFSET_Y + y);
        std::cout << '#';
    }
}

void GameEngine::drawUI() {
    ConsoleMgr::setColor(8);
    ConsoleMgr::gotoxy(0, WALL_OFFSET_Y + AREA_HEIGHT + 2);
    std::cout << " Arrow keys to move | Q/Esc: Quit                     ";
    ConsoleMgr::gotoxy(0, 1);
    std::cout << " SNAKE GAME - Eat food (@) to grow! Don't hit yourself!";
}

void GameEngine::drawScore() {
    ConsoleMgr::setColor(15);
    ConsoleMgr::gotoxy(0, 0);
    std::cout << " Score: " << score << "   ";
}

// ============================================================
// 标题画面
// ============================================================

void GameEngine::drawTitleScreen() {
    int cx = WALL_OFFSET_X + AREA_WIDTH / 2 - 10;
    int cy = WALL_OFFSET_Y + AREA_HEIGHT / 2 - 4;

    ConsoleMgr::setColor(11);
    ConsoleMgr::gotoxy(cx, cy);     std::cout << "╔═══════════════════════╗";
    ConsoleMgr::gotoxy(cx, cy + 1); std::cout << "║                       ║";
    ConsoleMgr::gotoxy(cx, cy + 2); std::cout << "║       SNAKE GAME      ║";
    ConsoleMgr::gotoxy(cx, cy + 3); std::cout << "║       贪 吃 蛇        ║";
    ConsoleMgr::gotoxy(cx, cy + 4); std::cout << "║                       ║";
    ConsoleMgr::gotoxy(cx, cy + 5); std::cout << "╚═══════════════════════╝";

    ConsoleMgr::setColor(14);
    ConsoleMgr::gotoxy(cx + 4, cy + 7);
    std::cout << "Press any key to start...";

    ConsoleMgr::setColor(8);
    ConsoleMgr::gotoxy(cx - 2, cy + 9);
    std::cout << "Use Arrow Keys to control the snake";
    ConsoleMgr::gotoxy(cx - 4, cy + 10);
    std::cout << "Avoid hitting yourself! Eat food to grow!";
}

void GameEngine::drawGameOverScreen() {
    int cx = WALL_OFFSET_X + AREA_WIDTH / 2 - 10;
    int cy = WALL_OFFSET_Y + AREA_HEIGHT / 2 - 3;

    ConsoleMgr::setColor(12);
    ConsoleMgr::gotoxy(cx, cy);     std::cout << "╔═══════════════════════╗";
    ConsoleMgr::gotoxy(cx, cy + 1); std::cout << "║     GAME OVER!        ║";
    ConsoleMgr::gotoxy(cx, cy + 2); std::cout << "║   You hit yourself!    ║";
    ConsoleMgr::gotoxy(cx, cy + 3); std::cout << "║                       ║";
    ConsoleMgr::gotoxy(cx, cy + 4); std::cout << "╚═══════════════════════╝";

    ConsoleMgr::setColor(15);
    ConsoleMgr::gotoxy(cx + 2, cy + 5);
    std::cout << "Final Score: " << score << "   ";

    ConsoleMgr::setColor(14);
    ConsoleMgr::gotoxy(cx - 2, cy + 7);
    std::cout << "Press R to restart or Q to quit   ";
}

void GameEngine::drawVictoryScreen() {
    int cx = WALL_OFFSET_X + AREA_WIDTH / 2 - 10;
    int cy = WALL_OFFSET_Y + AREA_HEIGHT / 2 - 3;

    ConsoleMgr::setColor(10);
    ConsoleMgr::gotoxy(cx, cy);     std::cout << "╔═══════════════════════╗";
    ConsoleMgr::gotoxy(cx, cy + 1); std::cout << "║    VICTORY!           ║";
    ConsoleMgr::gotoxy(cx, cy + 2); std::cout << "║  You filled the area! ║";
    ConsoleMgr::gotoxy(cx, cy + 3); std::cout << "║                       ║";
    ConsoleMgr::gotoxy(cx, cy + 4); std::cout << "╚═══════════════════════╝";

    ConsoleMgr::setColor(15);
    ConsoleMgr::gotoxy(cx + 2, cy + 5);
    std::cout << "Final Score: " << score << "   ";

    ConsoleMgr::setColor(14);
    ConsoleMgr::gotoxy(cx - 2, cy + 7);
    std::cout << "Press R to restart or Q to quit   ";
}

// ============================================================
// 状态处理
// ============================================================

void GameEngine::handleTitle() {
    drawTitleScreen();

    // 等待按键
    while (true) {
        if (_kbhit()) {
            int ch = _getch();
            if (ch == 224) {
                _getch(); // 丢弃方向键前导码
                continue;
            }
            break;
        }
        Sleep(50);
    }

    // 清除标题覆盖层，还原游戏画面
    // 简单做法：清除标题覆盖区域（画板中央）
    int cx = WALL_OFFSET_X + AREA_WIDTH / 2 - 10;
    int cy = WALL_OFFSET_Y + AREA_HEIGHT / 2 - 4;
    for (int row = 0; row <= 10; ++row) {
        ConsoleMgr::gotoxy(cx, cy + row);
        std::cout << "                          ";
    }

    state = GameState::Playing;
    gameLoop();
}

void GameEngine::handleGameOver() {
    drawGameOverScreen();
    while (true) {
        if (_kbhit()) {
            int ch = _getch();
            if (ch == 224) { _getch(); continue; }
            if (ch == 'r' || ch == 'R') {
                init();
                state = GameState::Playing;
                gameLoop();
                return; // gameLoop ended → back to run() while
            }
            if (ch == 'q' || ch == 'Q' || ch == 27) {
                state = GameState::Title;
                return;
            }
        }
        Sleep(50);
    }
}

void GameEngine::handleVictory() {
    drawVictoryScreen();
    while (true) {
        if (_kbhit()) {
            int ch = _getch();
            if (ch == 224) { _getch(); continue; }
            if (ch == 'r' || ch == 'R') {
                init();
                state = GameState::Playing;
                gameLoop();
                return;
            }
            if (ch == 'q' || ch == 'Q' || ch == 27) {
                state = GameState::Title;
                return;
            }
        }
        Sleep(50);
    }
}

// ============================================================
// 游戏主循环
// ============================================================

void GameEngine::gameLoop() {
    while (state == GameState::Playing) {
        processInput();
        // 如果 processInput 中按了 Q，state 不再是 Playing
        if (state != GameState::Playing) break;

        update();
        checkCollisions();
        render();
        sleep();
    }
}

// ============================================================
// 输入处理
// ============================================================

void GameEngine::processInput() {
    while (_kbhit()) {
        int ch = _getch();
        if (ch == 224 || ch == 0) {
            int arrow = _getch();
            Direction dir = Direction::None;
            switch (arrow) {
                case 72: dir = Direction::Up;    break;
                case 80: dir = Direction::Down;  break;
                case 75: dir = Direction::Left;  break;
                case 77: dir = Direction::Right; break;
            }
            if (dir != Direction::None)
                snake->setDirection(dir);
        } else {
            if (ch == 'q' || ch == 'Q' || ch == 27) {
                state = GameState::Title;
                return;
            }
        }
    }
}

// ============================================================
// 更新
// ============================================================

void GameEngine::update() {
    if (state != GameState::Playing) return;

    Pos nextHead = snake->getNextHeadPos();
    bool wrapped = false;
    int wx = nextHead.x;
    int wy = nextHead.y;

    // 穿墙处理
    if (wx < 1)            { wx = AREA_WIDTH;   wrapped = true; }
    else if (wx > AREA_WIDTH)  { wx = 1;                wrapped = true; }
    if (wy < 1)            { wy = AREA_HEIGHT;  wrapped = true; }
    else if (wy > AREA_HEIGHT) { wy = 1;                wrapped = true; }

    if (wrapped) {
        // 从对侧重新出现前先清除旧蛇头位置的字符
        ConsoleMgr::gotoxy(snake->getHeadPos().x, snake->getHeadPos().y);
        std::cout << ' ';
        snake->moveTo(Pos{wx, wy});
    } else {
        snake->move();
    }

    // 吃食物检测
    if (snake->getHeadPos() == foodMgr->getPosition()) {
        snake->grow();
        score += SCORE_PER_FOOD;
        drawScore();
        updateSpeed();

        // 生成新食物
        foodMgr->generate(*snake);

        // 检查胜利条件
        if (snake->getLength() >= AREA_WIDTH * AREA_HEIGHT) {
            state = GameState::Victory;
            return;
        }

        foodMgr->render();
    }
}

// ============================================================
// 碰撞检测
// ============================================================

void GameEngine::checkCollisions() {
    if (state != GameState::Playing) return;
    if (snake->checkSelfCollision()) {
        state = GameState::GameOver;
    }
}

// ============================================================
// 渲染
// ============================================================

void GameEngine::render() {
    drawScore();
}

// ============================================================
// 速度控制
// ============================================================

void GameEngine::updateSpeed() {
    int level = score / 50;
    switch (level) {
        case 0:  speedMs = 300; break;
        case 1:  speedMs = 200; break;
        case 2:  speedMs = 150; break;
        case 3:  speedMs = 100; break;
        default: speedMs = 60;  break;
    }
}

void GameEngine::sleep() {
    ::Sleep(speedMs);
}
