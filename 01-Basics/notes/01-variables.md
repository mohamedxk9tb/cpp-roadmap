# 01 - Variables

## A real-life hook

Think of your phone contacts. You save a name, and behind it the phone stores a number. You do not memorise the number. You ask for "Sara" and the phone finds it.

A variable works the same way. It is a named box in memory. You give it a name, you tell C++ what kind of thing goes inside, and later you use the name instead of the raw address. When I first started, I kept thinking variables were maths. `x = 5` looked like an equation to me. It is not. It is an instruction: put 5 in the box called `x`.

![Variables in memory](../../assets/basics/variables-memory.svg)

## What a variable actually is

A variable has three things: a type, a name, and a value. The type decides how much memory the box takes and what you can do with the value. The name is how you find it again. The value is what is inside right now, and it can change.

```cpp
#include <iostream>

int main() {
    int age = 20;
    double price = 49.99;
    char grade = 'A';
    bool isStudent = true;
    std::string name = "Mohamed";

    std::cout << name << " is " << age << " years old.\n";
    std::cout << "Price: " << price << ", grade: " << grade << "\n";
    std::cout << "Student? " << isStudent << "\n";
    return 0;
}
```

Walk through it line by line. `int age = 20;` creates an integer box called `age` and puts 20 in it. `double price = 49.99;` does the same for a decimal number. `char grade = 'A';` holds one single character, and note the single quotes. Double quotes are for strings. Mixing those up is a classic first-week error and the compiler message looks confusing until you spot the quotes. `bool isStudent = true;` holds true or false, nothing else. `std::string name = "Mohamed";` holds text. Strings need `#include <string>` in some setups, and including `<iostream>` often pulls it in anyway, but include it yourself to be safe in bigger files.

Expected output:

```text
Mohamed is 20 years old.
Price: 49.99, grade: A
Student? 1
```

That `1` at the end surprises people. `bool` prints as 1 for true and 0 for false unless you turn on `std::boolalpha`. Try adding `std::cout << std::boolalpha << isStudent << "\n";` and see it print `true`.

## Types you will use every day

| Type | Holds | Example |
|------|-------|---------|
| `int` | Whole numbers | `int score = 95;` |
| `double` | Decimal numbers | `double pi = 3.14159;` |
| `char` | One character | `char letter = 'z';` |
| `bool` | True or false | `bool passed = true;` |
| `std::string` | Text | `std::string city = "Cairo";` |

There are more, like `float`, `long`, and `unsigned int`, but you can live happily on these five for a long time. `double` beats `float` for most student work because it is more precise and the difference in speed does not matter here.

## Naming things well

Good names save future-you a lot of pain. `int a = 20;` tells nobody anything. `int studentAge = 20;` tells the story. Use camelCase or snake_case, pick one style and stick to it in a file. Start names with a letter or underscore. Do not start with a digit, and do not use spaces. C++ keywords like `int`, `return`, and `class` are off limits as names.

One mistake I actually made: I named a variable `count` in a file where I also wanted to use the standard library later, and things got weird. Short generic names collide. Be specific. `studentCount` is safer than `count`.

## `const` - the variable that refuses to change

Some values should never change after you set them. Pi. The number of days in a week. A maximum score. Mark them `const` and the compiler will stop you if you try to change them by accident.

```cpp
#include <iostream>

int main() {
    const double pi = 3.14159;
    const int maxScore = 100;

    double radius = 5.0;
    double area = pi * radius * radius;
    std::cout << "Area: " << area << "\n";
    std::cout << "Max score: " << maxScore << "\n";
    return 0;
}
```

Expected output:

```text
Area: 78.5397
Max score: 100
```

If you add `pi = 3.14;` after that first line, the compiler refuses. That refusal is a gift. It catches the bug at compile time instead of letting your program quietly compute the wrong answer at runtime.

## What happens in memory

```mermaid
flowchart LR
    A[name: age<br/>type: int<br/>value: 20] --> B[Memory address<br/>e.g. 0x7ffee4]
    C[name: price<br/>type: double<br/>value: 49.99] --> D[Memory address<br/>e.g. 0x7ffee8]
    E[name: name<br/>type: string<br/>value: Mohamed] --> F[Memory address<br/>e.g. 0x7fff00]
```

Each box lives at an address. You rarely need the address in this note, but knowing it exists makes pointers in note 08 far less mysterious.

## Common mistakes

**Using a variable before giving it a value.** `int x; std::cout << x;` prints garbage, whatever happened to be in that memory. Always initialise. `int x = 0;` costs nothing.

**Integer division.** `5 / 2` is `2` in C++, not `2.5`, because both sides are integers. If you want `2.5`, write `5.0 / 2` or `5 / 2.0`. I lost marks on a lab once because my average came out as a whole number and I stared at the code for twenty minutes before I saw it.

**Assigning the wrong type.** `int age = "twenty";` will not compile. `int age = 20.9;` compiles but chops off the `.9` and may warn you. Listen to warnings. That is why we compile with `-Wall -Wextra`.

**Forgetting the semicolon.** Every statement ends with `;`. The compiler error will point at the next line, not the missing one, which is annoying until you get used to it.

## Thinking questions

- Why does `bool` print as 1 and 0 by default? What would you change to print words instead?
- What happens if you store 300 in a `char`? Try it and read the warning.
- When should a value be `const`, and when should it stay changeable?

## Practice

1. Declare variables for your name, age, GPA, and whether you like coffee. Print them in one clean sentence each.
2. Write a program that stores a radius, computes the circle area with a `const double pi`, and prints the result.
3. Try `int a = 5; int b = 2;` then print `a / b`, `a % b`, and `a / 2.0`. Explain each result in a comment.

## Task

Do [Task 1](../tasks/task1.md) - a small profile program using every type from this note.
