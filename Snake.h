#ifndef SNAKE_H
#define SNAKE_H

#include "Utils.h"
#include <deque>

// ============================================================
// 蛇实体模块 - 蛇的数据结构、移动逻辑与渲染
// ============================================================

class Snake {
public:
    Snake(int startX, int startY);

    // 设置方向（含反向检测和缓冲）
    void setDirection(Direction dir);
    Direction getDirection() const;

    // 获取下一个蛇头位置（供 GameEngine 做碰撞预检和穿墙）
    Pos getNextHeadPos() const;

    // 标准移动（使用内部计算的新蛇头）
    void move();

    // 强制移动到指定位置（由 GameEngine 穿墙处理后调用）
    void moveTo(const Pos& forcedHead);

    // 标记增长
    void grow();
    bool willGrow() const;

    // 自碰撞检测
    bool checkSelfCollision() const;
    bool isOnSnake(const Pos& pos) const;

    // 渲染
    void render() const;

    // 访问器
    const Pos& getHeadPos() const;
    const std::deque<Pos>& getBody() const;
    int getLength() const;

private:
    std::deque<Pos> body;
    Direction currentDir;
    Direction nextDir;
    bool pendingGrow;

    Pos calculateNewHead() const;

    // 内部渲染辅助（被 move / moveTo 共用）
    void applyMove(const Pos& newHead);
};

#endif // SNAKE_H
