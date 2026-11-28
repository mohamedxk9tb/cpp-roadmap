#include <iostream>
#include <limits>

void printMenu() {
    std::cout << "\n--- Calculator ---\n";
    std::cout << "1. Add\n";
    std::cout << "2. Subtract\n";
    std::cout << "3. Multiply\n";
    std::cout << "4. Divide\n";
    std::cout << "5. Quit\n";
    std::cout << "Choose an option: ";
}

bool readNumber(const char* prompt, double& value) {
    std::cout << prompt;
    if (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "That was not a number.\n";
        return false;
    }
    return true;
}

int main() {
    int choice = 0;
    do {
        printMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter a number from 1 to 5.\n";
            continue;
        }

        if (choice == 5) {
            std::cout << "Goodbye!\n";
            break;
        }
        if (choice < 1 || choice > 5) {
            std::cout << "Invalid choice. Try again.\n";
            continue;
        }

        double a = 0.0;
        double b = 0.0;
        if (!readNumber("Enter first number: ", a)) {
            continue;
        }
        if (!readNumber("Enter second number: ", b)) {
            continue;
        }

        switch (choice) {
            case 1:
                std::cout << "Result: " << a + b << "\n";
                break;
            case 2:
                std::cout << "Result: " << a - b << "\n";
                break;
            case 3:
                std::cout << "Result: " << a * b << "\n";
                break;
            case 4:
                if (b == 0.0) {
                    std::cout << "Cannot divide by zero.\n";
                } else {
                    std::cout << "Result: " << a / b << "\n";
                }
                break;
            default:
                break;
        }
    } while (true);
    return 0;
}
