# 03 - Inheritance

## A real-life hook

Every student at your university has a name, an ID, and an email. A teaching assistant is a student, plus a salary and a course to teach. A professor is also a person with a name and email, plus a department. You would not copy the name and email fields into three separate classes. You write them once, in a base class, and let the others inherit them.

Inheritance is code reuse with a family tree.

![Inheritance diagram](../../assets/oop/inheritance.svg)

## The idea in one paragraph

A derived class inherits the members of a base class and adds its own. The derived class is a more specific version of the base. We say "a TeachingAssistant is a Student" and the code should read that way too. `protected` sits between `private` and `public`: derived classes can see it, outside code cannot.

```cpp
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
```

Expected output:

```
Mona (mona@uni.edu)
Mona has GPA 3.8.
Karim (karim@uni.edu)
Karim has GPA 3.9.
Karim assists Data Structures.
```

### Walkthrough, line by line

- `class Student : public Person` says Student inherits publicly from Person. Public inheritance means "is a". A Student is a Person.
- `protected:` on `name` and `email` is the key choice here. `Student` and `TeachingAssistant` can read `name` directly, but `main` cannot. If these were `private`, the derived classes could not touch them at all.
- `Student(std::string n, std::string e, double g) : Person(n, e), gpa(g)` calls the base constructor first. The base part of the object is built before the derived part. That order is fixed: base first, then derived.
- `ta.introduce()` works even though `introduce` is only written in `Person`. Inherited functions come along for free.
- `ta.showGpa()` works because a TeachingAssistant is a Student, and a Student is a Person. The chain stacks.
- Notice what a TA cannot do: it cannot call something that only exists on a plain Student's sibling, because there is none here. Inheritance goes down, not sideways.

## A picture of it

```mermaid
classDiagram
    Person <|-- Student
    Student <|-- TeachingAssistant
    class Person {
        #string name
        #string email
        +introduce()
    }
    class Student {
        -double gpa
        +showGpa()
    }
    class TeachingAssistant {
        -string course
        +showDuty()
    }
```

The arrows point from child up to parent. Read "TeachingAssistant is a Student is a Person".

## Common mistakes

1. **Inheriting just to reuse code when there is no "is a" relationship.** A Car is not an Engine. A Car has an Engine. That is composition, not inheritance. If the sentence "X is a Y" sounds wrong, do not inherit.
2. **Forgetting the base constructor call.** If the base has no default constructor, the derived constructor must call it in the initializer list, or the code will not compile.
3. **Using `private` inheritance by accident.** Writing `class Student : Person` without `public` makes inheritance private by default for classes. Always write `public` explicitly.
4. **Deep inheritance chains.** Three levels is usually fine. Six levels means every change at the top shakes the whole tree. Prefer a shallow tree.

Ask yourself before you inherit: would I ever use a base-class pointer to point at this derived object? If the answer is no, think twice.

## Practice

1. Add a `Professor` class that inherits from `Person` and adds a department.
2. Add a `printInfo` function to `Person` and override the idea in `Student` to include the GPA. What goes wrong without `virtual`? That question is the doorway to the next note.
3. Draw the family tree for a university system with Person, Student, Professor, and Course. Which links are inheritance, and which are just "has a"?

## Try it yourself

Work through [Task 3](../tasks/task3-inheritance.md).
