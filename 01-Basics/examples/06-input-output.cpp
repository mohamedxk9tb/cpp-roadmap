#include <iomanip>
#include <iostream>
#include <string>

int main() {
    std::string name;
    int age = 0;
    std::cout << "Enter your name: ";
    if (!(std::cin >> name)) {
        std::cout << "That was not a name.\n";
        return 1;
    }
    std::cout << "Enter your age: ";
    if (!(std::cin >> age)) {
        std::cout << "That was not a number.\n";
        return 1;
    }
    std::cout << "Hello " << name << ", you are " << age << " years old.\n";
    std::cout << std::fixed << std::setprecision(2) << 3.14159265 << "\n";
    return 0;
}
