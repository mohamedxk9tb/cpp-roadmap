#include <iostream>

int main() {
    int total = 17;
    int students = 5;
    std::cout << "Wrong average: " << total / students << "\n";
    std::cout << "Right average: " << static_cast<double>(total) / students << "\n";

    double value = 9.7;
    std::cout << "whole: " << static_cast<int>(value) << "\n";
    std::cout << "letter: " << static_cast<char>(65) << "\n";
    return 0;
}
