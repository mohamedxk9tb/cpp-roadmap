#include "Student.h"

#include <iostream>
#include <utility>

Student::Student(std::string name, int id, double gpa)
    : name(std::move(name)), id(id) {
    setGpa(gpa);
}

std::string Student::getName() const {
    return name;
}

int Student::getId() const {
    return id;
}

double Student::getGpa() const {
    return gpa;
}

bool Student::setGpa(double newGpa) {
    if (newGpa < 0.0 || newGpa > 4.0) {
        return false;
    }
    gpa = newGpa;
    return true;
}

void Student::print() const {
    std::cout << "ID " << id << " | " << name << " | GPA " << gpa << "\n";
}
