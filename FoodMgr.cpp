#include "FoodMgr.h"
#include "ConsoleMgr.h"
#include <iostream>
#include <vector>

static const char FOOD_CHAR  = '@';
static const int  COLOR_FOOD = 14; // 黄色

FoodMgr::FoodMgr(int areaWidth, int areaHeight)
    : areaWidth(areaWidth)
    , areaHeight(areaHeight)
    , position{ -1, -1 }
{
}

bool FoodMgr::isValidFoodPos(const Pos& pos, const Snake& snake) const {
    // 检查是否在游戏区域内（墙壁在 0 和 width+1 / height+1）
    if (pos.x < 1 || pos.x > areaWidth || pos.y < 1 || pos.y > areaHeight)
        return false;
    // 检查是否被蛇占据
    if (snake.isOnSnake(pos))
        return false;
    return true;
}

void FoodMgr::generate(const Snake& snake) {
    // 如果蛇已占满区域，不生成（由 GameEngine 检测胜利）
    int totalCells = areaWidth * areaHeight;
    if (snake.getLength() >= totalCells) {
        position = Pos{ -1, -1 };
        return;
    }

    // 策略：如果蛇占面积 < 60%，用拒绝采样
    // 如果 >= 60%，构建空闲列表
    if (snake.getLength() < totalCells * 0.6) {
        // 拒绝采样
        const int MAX_ATTEMPTS = 500;
        for (int attempt = 0; attempt < MAX_ATTEMPTS; ++attempt) {
            Pos p;
            p.x = Utils::randomInt(1, areaWidth);
            p.y = Utils::randomInt(1, areaHeight);
            if (isValidFoodPos(p, snake)) {
                position = p;
                return;
            }
        }
        // 拒绝采样失败，回退到候选列表法
    }

    // 候选列表法：遍历所有格子，收集空闲坐标
    std::vector<Pos> candidates;
    candidates.reserve(totalCells - snake.getLength());
    for (int y = 1; y <= areaHeight; ++y) {
        for (int x = 1; x <= areaWidth; ++x) {
            Pos p{x, y};
            if (!snake.isOnSnake(p)) {
                candidates.push_back(p);
            }
        }
    }

    if (!candidates.empty()) {
        int idx = Utils::randomInt(0, static_cast<int>(candidates.size()) - 1);
        position = candidates[idx];
    } else {
        position = Pos{ -1, -1 };
    }
}

const Pos& FoodMgr::getPosition() const {
    return position;
}

void FoodMgr::render() const {
    if (position.x < 0 || position.y < 0) return;
    ConsoleMgr::setColor(COLOR_FOOD);
    ConsoleMgr::gotoxy(position.x, position.y);
    std::cout << FOOD_CHAR;
}

bool FoodMgr::isEaten(const Snake& snake) const {
    return snake.getHeadPos() == position;
}
