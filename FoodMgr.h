#ifndef FOODMGR_H
#define FOODMGR_H

#include "Utils.h"
#include "Snake.h"

// ============================================================
// 食物管理模块 - 食物坐标生成与放置
// ============================================================

class FoodMgr {
public:
    FoodMgr(int areaWidth, int areaHeight);

    // 在空位生成新食物
    void generate(const Snake& snake);

    // 获取食物位置
    const Pos& getPosition() const;

    // 绘制食物
    void render() const;

    // 检查食物是否被蛇头吃到
    bool isEaten(const Snake& snake) const;

private:
    int areaWidth;
    int areaHeight;
    Pos position;

    // 判断位置是否有效（不被蛇占据且不超出边界）
    bool isValidFoodPos(const Pos& pos, const Snake& snake) const;
};

#endif // FOODMGR_H
