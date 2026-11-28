#include <iostream>
#include <string>
#include <vector>

int globalScore = 100;

int main() {
    auto age = 20;
    auto price = 49.99;
    auto name = std::string{"Sara"};
    auto numbers = std::vector<int>{1, 2, 3};
    std::cout << age << ", " << price << ", " << name << "\n";
    std::cout << "Numbers: ";
    for (const auto& n : numbers) {
        std::cout << n << " ";
    }
    std::cout << "\n";

    std::cout << "Global is " << globalScore << "\n";
    int x = 10;
    if (x > 5) {
        int y = 20;
        std::cout << "x + y = " << x + y << "\n";
    }

    const int maxAttempts = 3;
    constexpr int squareOfFour = 4 * 4;
    std::cout << "Max attempts: " << maxAttempts << ", square: " << squareOfFour << "\n";
    return 0;
}
