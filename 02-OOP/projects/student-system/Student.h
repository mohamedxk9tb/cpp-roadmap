#pragma once

#include <string>

class Student {
private:
    std::string name;
    int id = 0;
    double gpa = 0.0;

public:
    Student(std::string name, int id, double gpa);

    std::string getName() const;
    int getId() const;
    double getGpa() const;

    bool setGpa(double newGpa);
    void print() const;
};
