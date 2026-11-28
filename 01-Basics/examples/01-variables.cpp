#include <iostream>
#include <string>

int main() {
    int age = 20;
    double price = 49.99;
    char grade = 'A';
    bool isStudent = true;
    std::string name = "Mohamed";

    std::cout << name << " is " << age << " years old.\n";
    std::cout << "Price: " << price << ", grade: " << grade << "\n";
    std::cout << "Student? " << std::boolalpha << isStudent << "\n";

    const double pi = 3.14159;
    double radius = 5.0;
    std::cout << "Area: " << pi * radius * radius << "\n";
    return 0;
}
