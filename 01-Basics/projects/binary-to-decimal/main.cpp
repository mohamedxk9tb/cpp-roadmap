#include <iostream>
#include <string>

bool isBinary(const std::string& text) {
    if (text.empty()) {
        return false;
    }
    for (char c : text) {
        if (c != '0' && c != '1') {
            return false;
        }
    }
    return true;
}

long long binaryToDecimal(const std::string& binary) {
    long long result = 0;
    for (char c : binary) {
        result = result * 2 + (c - '0');
    }
    return result;
}

std::string decimalToBinary(long long value) {
    if (value == 0) {
        return "0";
    }
    std::string result;
    while (value > 0) {
        result = static_cast<char>('0' + (value % 2)) + result;
        value /= 2;
    }
    return result;
}

int main() {
    std::cout << "1. Binary to decimal\n";
    std::cout << "2. Decimal to binary\n";
    std::cout << "Choose an option: ";
    int choice = 0;
    if (!(std::cin >> choice)) {
        std::cout << "Invalid choice.\n";
        return 1;
    }

    if (choice == 1) {
        std::cout << "Enter a binary number: ";
        std::string binary;
        std::cin >> binary;
        if (!isBinary(binary)) {
            std::cout << "That is not a binary number. Use only 0 and 1.\n";
            return 1;
        }
        if (binary.length() > 62) {
            std::cout << "That number is too long for this program.\n";
            return 1;
        }
        std::cout << binary << " in decimal is " << binaryToDecimal(binary) << "\n";
    } else if (choice == 2) {
        std::cout << "Enter a decimal number: ";
        long long value = 0;
        if (!(std::cin >> value) || value < 0) {
            std::cout << "Please enter a non-negative integer.\n";
            return 1;
        }
        std::cout << value << " in binary is " << decimalToBinary(value) << "\n";
    } else {
        std::cout << "Invalid choice.\n";
        return 1;
    }
    return 0;
}
