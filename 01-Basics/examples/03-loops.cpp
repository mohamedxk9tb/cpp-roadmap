#include <iostream>

int main() {
    for (int i = 1; i <= 5; ++i) {
        std::cout << "Count: " << i << "\n";
    }
    for (int i = 1; i <= 10; ++i) {
        if (i == 3) {
            continue;
        }
        if (i == 8) {
            break;
        }
        std::cout << i << " ";
    }
    std::cout << "\n";
    for (int row = 1; row <= 3; ++row) {
        for (int col = 1; col <= 3; ++col) {
            std::cout << row << "," << col << "  ";
        }
        std::cout << "\n";
    }
    return 0;
}
