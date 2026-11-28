#include <iostream>

int main() {
    int scores[5] = {85, 90, 78, 92, 88};
    scores[1] = 95;
    std::cout << "All scores: ";
    for (int i = 0; i < 5; ++i) {
        std::cout << scores[i] << " ";
    }
    std::cout << "\n";

    int grid[2][3] = {{1, 2, 3}, {4, 5, 6}};
    for (int row = 0; row < 2; ++row) {
        for (int col = 0; col < 3; ++col) {
            std::cout << grid[row][col] << " ";
        }
        std::cout << "\n";
    }
    return 0;
}
