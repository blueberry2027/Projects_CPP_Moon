#include "Utils.h"
#include <random>

namespace Utils {

int randomInt(int min, int max) {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

bool isOppositeDirection(Direction a, Direction b) {
    if (a == Direction::None || b == Direction::None)
        return false;
    return (a == Direction::Up && b == Direction::Down) ||
           (a == Direction::Down && b == Direction::Up) ||
           (a == Direction::Left && b == Direction::Right) ||
           (a == Direction::Right && b == Direction::Left);
}

} // namespace Utils
