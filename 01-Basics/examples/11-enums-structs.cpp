#include <iostream>
#include <string>

enum class Level {
    Freshman,
    Sophomore,
    Junior,
    Senior
};

struct Student {
    std::string name;
    int age = 0;
    double gpa = 0.0;
    Level level = Level::Freshman;
};

int main() {
    Student s1{"Sara", 20, 3.7, Level::Junior};
    Student s2{"Omar", 21, 3.4, Level::Senior};
    std::cout << s1.name << ", age " << s1.age << ", GPA " << s1.gpa << "\n";
    std::cout << s2.name << ", age " << s2.age << ", GPA " << s2.gpa << "\n";
    if (s1.level == Level::Junior) {
        std::cout << "Sara is a junior.\n";
    }
    return 0;
}
