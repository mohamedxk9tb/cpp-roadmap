#include <iostream>
#include <vector>

#include "Student.h"

int main() {
    std::vector<Student> students;
    students.emplace_back("Sara Ahmed", 101, 3.7);
    students.emplace_back("Omar Ali", 102, 3.2);
    students.emplace_back("Mona Hassan", 103, 3.9);

    std::cout << "All students:\n";
    for (const auto& student : students) {
        student.print();
    }

    std::cout << "\nTrying to set an invalid GPA for Omar:\n";
    if (!students[1].setGpa(5.0)) {
        std::cout << "Rejected: GPA must be between 0.0 and 4.0.\n";
    }
    students[1].setGpa(3.5);

    std::cout << "\nTop student (highest GPA):\n";
    const Student* top = &students[0];
    for (const auto& student : students) {
        if (student.getGpa() > top->getGpa()) {
            top = &student;
        }
    }
    top->print();

    std::cout << "\nFinal list:\n";
    for (const auto& student : students) {
        student.print();
    }
    return 0;
}
