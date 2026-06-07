#ifndef UTILS_H
#define UTILS_H

// ============================================================
// 工具模块 - 通用数据结构与辅助函数
// ============================================================

// 坐标结构
struct Pos {
    int x;  // 列（水平）
    int y;  // 行（垂直）

    bool operator==(const Pos& other) const {
        return x == other.x && y == other.y;
    }
    bool operator!=(const Pos& other) const {
        return !(*this == other);
    }
};

// 方向枚举
enum class Direction {
    Up,
    Down,
    Left,
    Right,
    None
};

// 游戏状态枚举
enum class GameState {
    Title,
    Playing,
    GameOver,
    Victory
};

namespace Utils {

// 随机数生成 [min, max] 闭区间
int randomInt(int min, int max);

// 判断两方向是否相反
bool isOppositeDirection(Direction a, Direction b);

} // namespace Utils

#endif // UTILS_H
