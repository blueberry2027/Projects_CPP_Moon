#include "Snake.h"
#include "ConsoleMgr.h"
#include <iostream>

static const char HEAD_CHAR = '@';
static const char BODY_CHAR = 'O';
static const char TAIL_CHAR = 'o';

static const int COLOR_HEAD = 11;
static const int COLOR_BODY = 10;
static const int COLOR_TAIL = 2;

Snake::Snake(int startX, int startY)
    : currentDir(Direction::None)
    , nextDir(Direction::None)
    , pendingGrow(false)
{
    body.push_back(Pos{startX, startY});
    body.push_back(Pos{startX - 1, startY});
    body.push_back(Pos{startX - 2, startY});
}

void Snake::setDirection(Direction dir) {
    if (Utils::isOppositeDirection(dir, currentDir)) return;
    if (Utils::isOppositeDirection(dir, nextDir))    return;
    nextDir = dir;
}

Direction Snake::getDirection() const {
    return currentDir;
}

Pos Snake::calculateNewHead() const {
    Pos head = body.front();
    Direction dir = (nextDir != Direction::None) ? nextDir : currentDir;
    switch (dir) {
        case Direction::Up:    head.y--; break;
        case Direction::Down:  head.y++; break;
        case Direction::Left:  head.x--; break;
        case Direction::Right: head.x++; break;
        default: break;
    }
    return head;
}

Pos Snake::getNextHeadPos() const {
    if (currentDir == Direction::None && nextDir == Direction::None)
        return body.front();
    return calculateNewHead();
}

void Snake::applyMove(const Pos& newHead) {
    // 擦除旧蛇尾
    if (!pendingGrow && body.size() >= 2) {
        ConsoleMgr::gotoxy(body.back().x, body.back().y);
        std::cout << ' ';
    }

    // 插入新蛇头
    body.push_front(newHead);

    // 增长 / 移除尾部
    if (!pendingGrow) {
        body.pop_back();
    } else {
        pendingGrow = false;
    }

    // 绘制新蛇头
    ConsoleMgr::setColor(COLOR_HEAD);
    ConsoleMgr::gotoxy(newHead.x, newHead.y);
    std::cout << HEAD_CHAR;

    // 原蛇头 → 身体
    if (body.size() >= 2) {
        ConsoleMgr::setColor(COLOR_BODY);
        ConsoleMgr::gotoxy(body[1].x, body[1].y);
        std::cout << BODY_CHAR;
    }

    // 新蛇尾
    if (body.size() >= 2) {
        ConsoleMgr::setColor(COLOR_TAIL);
        ConsoleMgr::gotoxy(body.back().x, body.back().y);
        std::cout << TAIL_CHAR;
    }
}

void Snake::move() {
    if (nextDir != Direction::None) {
        currentDir = nextDir;
    }
    if (currentDir == Direction::None) return;

    Pos newHead = calculateNewHead();
    applyMove(newHead);
}

void Snake::moveTo(const Pos& forcedHead) {
    if (nextDir != Direction::None) {
        currentDir = nextDir;
    }
    if (currentDir == Direction::None) return;

    applyMove(forcedHead);
}

void Snake::grow() {
    pendingGrow = true;
}

bool Snake::willGrow() const {
    return pendingGrow;
}

bool Snake::checkSelfCollision() const {
    if (body.size() < 2) return false;
    const Pos& head = body.front();
    for (size_t i = 1; i < body.size(); ++i) {
        if (head == body[i]) return true;
    }
    return false;
}

bool Snake::isOnSnake(const Pos& pos) const {
    for (const auto& seg : body) {
        if (seg == pos) return true;
    }
    return false;
}

void Snake::render() const {
    if (body.empty()) return;
    ConsoleMgr::setColor(COLOR_HEAD);
    ConsoleMgr::gotoxy(body.front().x, body.front().y);
    std::cout << HEAD_CHAR;

    ConsoleMgr::setColor(COLOR_BODY);
    for (size_t i = 1; i + 1 < body.size(); ++i) {
        ConsoleMgr::gotoxy(body[i].x, body[i].y);
        std::cout << BODY_CHAR;
    }

    if (body.size() >= 2) {
        ConsoleMgr::setColor(COLOR_TAIL);
        ConsoleMgr::gotoxy(body.back().x, body.back().y);
        std::cout << TAIL_CHAR;
    }
}

const Pos& Snake::getHeadPos() const {
    return body.front();
}

const std::deque<Pos>& Snake::getBody() const {
    return body;
}

int Snake::getLength() const {
    return static_cast<int>(body.size());
}
