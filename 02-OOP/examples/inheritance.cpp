#include <iostream>
#include <string>

class Person {
protected:
    std::string name;
    std::string email;

public:
    Person(std::string n, std::string e) : name(n), email(e) {}

    void introduce() const {
        std::cout << name << " (" << email << ")\n";
    }
};

class Student : public Person {
private:
    double gpa = 0.0;

public:
    Student(std::string n, std::string e, double g)
        : Person(n, e), gpa(g) {}

    void showGpa() const {
        std::cout << name << " has GPA " << gpa << ".\n";
    }
};

class TeachingAssistant : public Student {
private:
    std::string course;

public:
    TeachingAssistant(std::string n, std::string e, double g, std::string c)
        : Student(n, e, g), course(c) {}

    void showDuty() const {
        std::cout << name << " assists " << course << ".\n";
    }
};

int main() {
    Student s{"Mona", "mona@uni.edu", 3.8};
    s.introduce();
    s.showGpa();

    TeachingAssistant ta{"Karim", "karim@uni.edu", 3.9, "Data Structures"};
    ta.introduce();
    ta.showGpa();
    ta.showDuty();
}
