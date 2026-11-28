#include <iostream>

void addBonus(int& score) {
    score += 5;
}

void swapValues(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

int main() {
    int score = 90;
    int& ref = score;
    ref = 95;
    std::cout << "score: " << score << ", ref: " << ref << "\n";

    int myScore = 80;
    addBonus(myScore);
    std::cout << "Score: " << myScore << "\n";

    int x = 3;
    int y = 7;
    swapValues(x, y);
    std::cout << "x = " << x << ", y = " << y << "\n";
    return 0;
}
