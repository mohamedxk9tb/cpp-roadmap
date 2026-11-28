#include <iostream>
#include <string>

int add(int a, int b) {
    return a + b;
}

void greet(const std::string& name) {
    std::cout << "Hello, " << name << "!\n";
}

int square(int n) {
    return n * n;
}

int main() {
    std::cout << "4 + 6 = " << add(4, 6) << "\n";
    greet("Sara");
    std::cout << "Square of 5 is " << square(5) << "\n";
    return 0;
}
