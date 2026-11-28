# 11 - Enums & Structs

## A real-life hook

A student record is not one value. It is a name, an age, a GPA, and a level, all belonging together. If you store those in four separate arrays, keeping them in sync becomes a nightmare. Change the order in one array and the names no longer match the ages.

Structs bundle related values into one named package. Enums give names to a fixed set of choices, so your code says `Level::Senior` instead of a magic number like 3 that nobody remembers the meaning of.

## Structs, grouping data

```cpp
#include <iostream>
#include <string>

struct Student {
    std::string name;
    int age = 0;
    double gpa = 0.0;
};

int main() {
    Student s1;
    s1.name = "Sara";
    s1.age = 20;
    s1.gpa = 3.7;

    Student s2{"Omar", 21, 3.4};

    std::cout << s1.name << ", age " << s1.age << ", GPA " << s1.gpa << "\n";
    std::cout << s2.name << ", age " << s2.age << ", GPA " << s2.gpa << "\n";
    return 0;
}
```

`struct Student` defines a new type with three members. `s1.name` reaches one member with the dot operator. You can fill members one by one, or initialise them all in braces in order, as with `s2`. The default values `= 0` and `= 0.0` in the definition mean a fresh `Student` never holds garbage for those members. I wish I had used defaults earlier. An uninitialised GPA once printed as a wild number in a demo, and I had to explain to the class that no, the student did not have a GPA of 4 billion.

Expected output:

```text
Sara, age 20, GPA 3.7
Omar, age 21, GPA 3.4
```

## Structs with functions

A struct can hold functions too, though that is a step toward classes, which come in the next section. For now, a small helper that belongs to the data is fine.

```cpp
#include <iostream>
#include <string>

struct Point {
    double x = 0.0;
    double y = 0.0;

    void print() const {
        std::cout << "(" << x << ", " << y << ")\n";
    }
};

int main() {
    Point p{3.0, 4.0};
    p.print();
    return 0;
}
```

`print() const` promises not to change the point. The `const` after the function name is that promise. Expected output: `(3, 4)`.

## Enums, named choices

```cpp
#include <iostream>

enum class Level {
    Freshman,
    Sophomore,
    Junior,
    Senior
};

int main() {
    Level myLevel = Level::Junior;

    if (myLevel == Level::Junior) {
        std::cout << "Third year. The hard year.\n";
    }

    if (myLevel == Level::Senior) {
        std::cout << "Final year.\n";
    } else {
        std::cout << "Not final year yet.\n";
    }
    return 0;
}
```

`enum class Level` creates a type whose only values are the four listed. `Level::Junior` reads clearly, and the compiler stops you from comparing a `Level` with a plain integer by accident. Behind the scenes, `Freshman` is 0, `Sophomore` is 1, and so on, but you should not rely on those numbers in your logic. Use the names.

Expected output:

```text
Third year. The hard year.
Not final year yet.
```

## Enums and structs together

This is the combination you will use in real programs: a struct holding an enum member.

```cpp
#include <iostream>
#include <string>

enum class Status {
    Active,
    Graduated,
    Suspended
};

struct Student {
    std::string name;
    Status status = Status::Active;
};

int main() {
    Student s{"Lina", Status::Graduated};

    if (s.status == Status::Graduated) {
        std::cout << s.name << " has graduated.\n";
    }
    return 0;
}
```

Expected output: `Lina has graduated.` Compare that with storing status as an `int` where 0 means active, 1 means graduated, and nobody remembers which is which after a week. Names win.

## Flow

```mermaid
flowchart TD
    A[struct Student] --> B[name: string]
    A --> C[age: int]
    A --> D[gpa: double]
    A --> E[status: Status enum]
    E --> F[Active / Graduated / Suspended]
```

## Common mistakes

**Plain enum vs enum class.** A plain `enum` leaks its names into the surrounding scope and converts to `int` silently. `enum class` keeps names scoped behind `Level::` and refuses silent conversion. Use `enum class` in new code.

**Forgetting the semicolon after a struct.** `struct Student { ... }` needs a `;` after the closing brace. The compiler error points somewhere confusing. Check that semicolon first.

**Uninitialised members.** Give members default values in the definition, or initialise every object in braces. Garbage GPA values are not a good look.

**Using magic numbers instead of enum names.** `if (level == 2)` means nothing to a reader. `if (level == Level::Junior)` explains itself.

## Thinking questions

- When should a group of values be a struct, and when should they stay separate variables?
- Why does `enum class` refuse to compare with an `int`? Is that annoying or protective?
- What would you add to `Student` next: a list of courses, or an ID? How would you store it?

## Practice

1. Define a `Book` struct with title, author, year, and price, create two books, and print them.
2. Define an enum class for traffic light colours, and write a function that prints what a driver should do for each colour.
3. Make an array of three `Student` structs, fill them, and print the one with the highest GPA.

## Task

Do [Task 11](../tasks/task11.md) - a student record manager with structs and enums.
