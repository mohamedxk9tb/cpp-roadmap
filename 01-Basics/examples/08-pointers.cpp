#include <iostream>

void doubleValue(int* n) {
    *n = *n * 2;
}

int main() {
    int age = 20;
    int* ptr = &age;
    std::cout << "Value: " << *ptr << "\n";
    *ptr = 21;
    std::cout << "Age after change: " << age << "\n";

    int* empty = nullptr;
    if (empty == nullptr) {
        std::cout << "Pointer is empty.\n";
    }

    int x = 5;
    doubleValue(&x);
    std::cout << "x is now " << x << "\n";

    int scores[3] = {10, 20, 30};
    int* p = scores;
    std::cout << *p << " " << *(p + 1) << " " << p[2] << "\n";
    return 0;
}
