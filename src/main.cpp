#include <iostream>
#include <vector>

constexpr int MAP_SIZE = 64;

int main() {
    std::vector<std::vector<char>> grid(MAP_SIZE, std::vector<char>(MAP_SIZE, '.'));

    // تجربة: وضع مبنى بسيط في وسط الخريطة
    for (int y = 30; y < 34; ++y)
        for (int x = 30; x < 34; ++x)
            grid[y][x] = 'B';

    // طباعة الخريطة نصياً كاختبار أولي
    for (const auto& row : grid) {
        for (char cell : row)
            std::cout << cell;
        std::cout << '\n';
    }
    return 0;
}
