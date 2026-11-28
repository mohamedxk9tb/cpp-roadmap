# 02 - Object-Oriented Programming in C++

Welcome to the section where C++ stops being a list of loose functions and starts looking like real software. We build classes that guard their own data, inherit sensibly, override behaviour through virtual functions, and clean up after themselves with destructors and smart pointers.

Work through the notes in order. Each note ends with practice and a link to its task, and each task is short on purpose. Do the task before you move on. Reading about a copy constructor is not the same as watching one run.

## Table of contents

| # | Note | What you will learn | Task |
|---|------|---------------------|------|
| 01 | [Classes and Objects](notes/01-classes.md) | Classes, objects, member functions | [Task 1](tasks/task1-classes.md) |
| 02 | [Encapsulation](notes/02-encapsulation.md) | private, getters, setters, validation | [Task 2](tasks/task2-encapsulation.md) |
| 03 | [Inheritance](notes/03-inheritance.md) | Base and derived classes, protected | [Task 3](tasks/task3-inheritance.md) |
| 04 | [Polymorphism](notes/04-polymorphism.md) | virtual, override, dynamic dispatch | [Task 4](tasks/task4-polymorphism.md) |
| 05 | [Abstraction](notes/05-abstraction.md) | Abstract classes, pure virtual functions | [Task 5](tasks/task5-abstraction.md) |
| 06 | [Constructors](notes/06-constructors.md) | Default, parameterized, copy, initializer lists | [Task 6](tasks/task6-constructors.md) |
| 07 | [Destructors](notes/07-destructors.md) | Cleanup, scope, virtual destructors | [Task 7](tasks/task7-destructors.md) |
| 08 | [Static Members](notes/08-static.md) | Shared data, static functions, counting objects | [Task 8](tasks/task8-static.md) |
| 09 | [Operator Overloading](notes/09-operator-overloading.md) | +, ==, << for your own types | [Task 9](tasks/task9-operator-overloading.md) |
| 10 | [Smart Pointers and RAII](notes/10-smart-pointers-raii.md) | unique_ptr, shared_ptr, weak_ptr, RAII | [Task 10](tasks/task10-smart-pointers.md) |
| 11 | [Move Semantics](notes/11-move-semantics.md) | Move constructor, std::move, Rule of 3/5/0 | [Task 11](tasks/task11-move-semantics.md) |
| 12 | [Templates Basics](notes/12-templates-basics.md) | Function and class templates | [Task 12](tasks/task12-templates.md) |

## Learning flow

1. **Notes 01 to 02** - Build a class, then lock its data down. If you only learn one idea from this section, let it be encapsulation.
2. **Notes 03 to 05** - Inheritance, then polymorphism, then abstraction. This is the classic trio, and the order matters. Polymorphism without inheritance makes little sense, and abstraction is polymorphism with a contract.
3. **Notes 06 to 08** - How objects are born, how they die, and what they share. Constructors and destructors are where most memory bugs are born too.
4. **Note 09** - Make your classes pleasant to use. A good `operator<<` is worth more than a clever design.
5. **Notes 10 to 11** - The modern C++ part. Smart pointers first, then move semantics. After these two, raw `new` and `delete` should feel old-fashioned, because they are.
6. **Note 12** - Templates. You have used them since day one (`std::vector` is one). Now you write your own.

## Projects

- [Student System](projects/student-system/README.md) - A small student record system, split into `Student.h` and `Student.cpp`.
- [Bank System](projects/bank-system/README.md) - Accounts with deposit, withdraw, and transfer, split into `BankAccount.h` and `BankAccount.cpp`.

Build each project with:

```bash
g++ -std=c++20 -Wall -Wextra -o /tmp/student-system projects/student-system/main.cpp projects/student-system/Student.cpp
g++ -std=c++20 -Wall -Wextra -o /tmp/bank-system projects/bank-system/main.cpp projects/bank-system/BankAccount.cpp
```

## Problems

- [Easy problems](problems/easy.md) - 6 problems, good for the first pass.
- [Medium problems](problems/medium.md) - 6 problems, good once the notes feel familiar.

## Exam

- [Exam](exam.md) - 10 MCQs, 5 short-answer questions, 3 coding and design tasks. Marked out of 100.
- [Exam solutions](exam-solutions.md) - Full answers and code. Try the exam first, then check.

## A note on style

Every code file in this section uses `std::` prefixes instead of a blanket using line for the whole `std` namespace. It is a few extra characters per line, and it stops name collisions before they start. The notes explain why in note 01. All code is C++20 and compiles clean with `-Wall -Wextra`.

## Navigation

- Prev: [01 - Basics](../01-Basics/README.md)
- Next: [03 - Data Structures](../03-Data-Structures/README.md)
