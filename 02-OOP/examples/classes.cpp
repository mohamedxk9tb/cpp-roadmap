#include <iostream>
#include <string>

class Student {
public:
    std::string name;
    int age = 0;
    double gpa = 0.0;

    void introduce() {
        std::cout << "Hi, I am " << name << ", " << age
                  << " years old, GPA " << gpa << ".\n";
    }
};

int main() {
    Student s1;
    s1.name = "Sara";
    s1.age = 20;
    s1.gpa = 3.7;
    s1.introduce();

    Student s2{"Omar", 21, 3.2};
    s2.introduce();
}
