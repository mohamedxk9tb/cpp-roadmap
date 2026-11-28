#include <iostream>
#include <string>

class Student {
private:
    std::string name;
    static int totalStudents;

public:
    explicit Student(std::string n) : name(n) {
        ++totalStudents;
    }

    ~Student() {
        --totalStudents;
    }

    static int getTotal() {
        return totalStudents;
    }

    void introduce() const {
        std::cout << name << " is one of "
                  << totalStudents << " students.\n";
    }
};

int Student::totalStudents = 0;

int main() {
    std::cout << "At start: " << Student::getTotal() << "\n";

    Student s1{"Sara"};
    Student s2{"Omar"};
    s1.introduce();
    s2.introduce();
    std::cout << "Total: " << Student::getTotal() << "\n";

    {
        Student s3{"Mona"};
        std::cout << "Inside block: " << Student::getTotal() << "\n";
    }
    std::cout << "After block: " << Student::getTotal() << "\n";
}
