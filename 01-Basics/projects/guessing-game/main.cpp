#include <iostream>
#include <limits>
#include <random>

int main() {
    std::random_device seed;
    std::mt19937 generator(seed());
    std::uniform_int_distribution<int> range(1, 100);
    const int secret = range(generator);
    const int maxTries = 7;

    std::cout << "I picked a number from 1 to 100.\n";
    std::cout << "You have " << maxTries << " tries. Good luck!\n";

    for (int attempt = 1; attempt <= maxTries; ++attempt) {
        std::cout << "Try " << attempt << "/" << maxTries << ". Your guess: ";
        int guess = 0;
        if (!(std::cin >> guess)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "That was not a number. That try still counts, be careful.\n";
            continue;
        }
        if (guess < 1 || guess > 100) {
            std::cout << "Out of range. Pick 1 to 100.\n";
            continue;
        }
        if (guess == secret) {
            std::cout << "Correct! You got it in " << attempt << " tries.\n";
            return 0;
        }
        if (guess < secret) {
            std::cout << "Higher.\n";
        } else {
            std::cout << "Lower.\n";
        }
    }

    std::cout << "Out of tries. The number was " << secret << ".\n";
    return 0;
}
