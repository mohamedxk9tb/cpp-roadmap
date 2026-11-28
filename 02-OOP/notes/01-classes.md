# 01 - Classes and Objects

## A real-life hook

Think about your phone contacts. Each contact has a name, a number, maybe a photo. They are all the same kind of thing, but each one holds different values. That is exactly what a class is. A class is the blank contact form. An object is one filled-in contact.

I used to write C++ with ten loose variables for one student: `name1`, `age1`, `gpa1`, then `name2`, `age2`... It worked for two students. It fell apart at ten. A class fixed that mess in one move.

![Classes diagram](../../assets/oop/classes.svg)

## What a class actually is

A class groups data and the functions that work on that data into one unit. The data members are the facts. The member functions are the actions.

```cpp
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
```

Expected output:

```
Hi, I am Sara, 20 years old, GPA 3.7.
Hi, I am Omar, 21 years old, GPA 3.2.
```

### Walkthrough, line by line

- `class Student {` starts the blueprint. Nothing exists in memory yet.
- `public:` means the stuff after it can be touched from outside. We will meet `private` in the next note, and it changes everything.
- `std::string name;` is a data member. Every `Student` object gets its own copy.
- `int age = 0;` gives a safe default. Without it, `age` could hold garbage. I learned that the hard way when a program printed `age = 32767`.
- `void introduce()` is a member function. It can read the object's own members directly, no parameters needed for `name` or `age`.
- `Student s1;` creates a real object on the stack. Now memory exists.
- `s1.name = "Sara";` sets that object's field. `s2` is untouched.
- `Student s2{"Omar", 21, 3.2};` builds the object already filled in. This is aggregate initialization, and it works because all members are public and there is no custom constructor yet.

Why `std::` everywhere instead of one blanket using line at the top? Short answer: that blanket line pulls every name from `std` into your file, and sooner or later two names collide. In a small homework file you will not notice. In a real project with three libraries, you will. Writing `std::cout` costs five characters and saves a confusing afternoon. We use `std::` in every file in this section.

## A picture of it

```mermaid
classDiagram
    class Student {
        +string name
        +int age
        +double gpa
        +introduce()
    }
```

Read it like this: one box is the class, the plus signs mean public, and each `Student` object is a separate copy of that box with its own values.

## Common mistakes

1. **Forgetting the semicolon after the class.** `class Student { ... }` needs `;` at the end. The compiler error looks scary and points at the next line. It is just a missing semicolon.
2. **Using an object before you fill it.** Default-initialize your members (`= 0`, `= 0.0`) so a forgotten assignment prints 0 instead of garbage.
3. **Putting everything in `main`.** If you have three functions that all take the same five variables, those five variables probably belong in a class.
4. **Thinking the class is the object.** The class is the recipe. `s1` and `s2` are two cakes from the same recipe.

## Practice

1. Make a `Book` class with `title`, `author`, and `pages`. Add a function that prints them.
2. Create three `Book` objects and print all three. Which one would break if you forgot to set `pages`?
3. What happens if you remove `public:`? Try it and read the error.

## Try it yourself

Work through [Task 1](../tasks/task1-classes.md). It asks you to build a `Car` class from scratch, and it is short on purpose.
