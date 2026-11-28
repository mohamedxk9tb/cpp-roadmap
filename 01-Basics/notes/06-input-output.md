# 06 - Input / Output

## A real-life hook

A program that never listens is a poster, not a tool. It shows the same thing to everyone. Input is what turns it into a conversation. The user types something, the program reacts, and suddenly the same code feels personal.

I still remember the first time a program printed my own name back at me. It was a tiny thing, five lines, but it felt alive in a way a hardcoded print never did.

## Output with cout

```cpp
#include <iostream>

int main() {
    std::cout << "Hello, world!\n";
    std::cout << "I am " << 20 << " years old.\n";

    double price = 12.5;
    std::cout << "Price: $" << price << "\n";
    return 0;
}
```

`std::cout` sends text to the screen. `<<` chains pieces together, text and variables in one line. `"\n"` is a newline. `std::endl` also ends a line, but it flushes the output each time, which is slower. Prefer `"\n"` unless you have a reason to flush.

Expected output:

```text
Hello, world!
I am 20 years old.
Price: $12.5
```

## Input with cin

```cpp
#include <iostream>
#include <string>

int main() {
    std::string name;
    int age = 0;

    std::cout << "Enter your name: ";
    std::cin >> name;
    std::cout << "Enter your age: ";
    std::cin >> age;

    std::cout << "Hello " << name << ", you are " << age << " years old.\n";
    return 0;
}
```

`std::cin >> name` waits for the user to type and press Enter, then stores the input. `>>` is the extraction operator, the mirror of `<<`. The prompt printed before it matters more than people think. Without a prompt, the program sits silently and the user has no idea it is waiting.

Sample run:

```text
Enter your name: Sara
Enter your age: 21
Hello Sara, you are 21 years old.
```

## The space problem, and getline

Here is the trap. `cin >> name` stops at the first space. Type "Sara Ahmed" and `name` gets only "Sara". The rest stays in the input buffer and messes up the next read.

```cpp
#include <iostream>
#include <string>

int main() {
    std::string fullName;

    std::cout << "Enter your full name: ";
    std::getline(std::cin, fullName);

    std::cout << "Hello, " << fullName << "!\n";
    return 0;
}
```

`std::getline(std::cin, fullName)` reads the whole line, spaces included. Use it whenever the input can contain spaces. One more trap: after `cin >> age`, a newline is left in the buffer, and a `getline` straight after it reads that empty newline instead of the real line. Fix it with `std::cin.ignore();` before the `getline`, or better, read everything with `getline` and convert numbers yourself in small programs.

Sample run:

```text
Enter your full name: Sara Ahmed
Hello, Sara Ahmed!
```

## Checking that input worked

Users type the wrong thing. They type "abc" where a number belongs. If you do not check, `cin` fails silently and your variable keeps its old value while the program carries on as if nothing happened.

```cpp
#include <iostream>

int main() {
    int age = 0;

    std::cout << "Enter your age: ";
    if (!(std::cin >> age)) {
        std::cout << "That was not a number. Try again.\n";
        return 1;
    }

    std::cout << "Age: " << age << "\n";
    return 0;
}
```

`if (!(std::cin >> age))` tests the stream itself. If the read fails, the condition is true. Returning 1 from `main` signals an error to the operating system, while 0 means success. In a real program you would clear the error and ask again in a loop. Note 03 showed the loop shape for that.

## Formatting numbers

```cpp
#include <iomanip>
#include <iostream>

int main() {
    double pi = 3.14159265;
    std::cout << std::fixed << std::setprecision(2) << pi << "\n";
    std::cout << std::setw(10) << 42 << "|\n";
    return 0;
}
```

`std::fixed` with `std::setprecision(2)` prints two digits after the decimal point. `std::setw(10)` pads the next output to ten characters wide. These live in `<iomanip>`. Money, tables, and reports all need them sooner or later.

Expected output:

```text
3.14
        42|
```

## Flow

```mermaid
flowchart TD
    A[Print prompt] --> B[User types input]
    B --> C{Read succeeded?}
    C -- Yes --> D[Use the value]
    C -- No --> E[Print error]
    E --> F[Ask again or exit]
    D --> G[Print result]
```

## Common mistakes

**No prompt before input.** The program looks frozen. Always print what you want before you read it.

**Mixing `cin >>` and `getline` without clearing the buffer.** The leftover newline eats your next line. This is the single most reported beginner bug in C++ input, and now you know it exists before it bites you.

**Ignoring failed input.** Check the stream, especially when the input comes from a user who is in a hurry.

**Using `endl` everywhere.** It works, but it is slower than `"\n"` because it flushes each time. In a loop printing a thousand lines, you will feel the difference.

## Thinking questions

- Why does `cin >>` stop at a space? What kind of input is it designed for?
- What should a program do when input fails: exit, or ask again? What changes your answer?
- When would you want to flush output right away instead of letting it buffer?

## Practice

1. Ask for two numbers and print their sum, difference, product, and quotient with two decimal places.
2. Ask for a full name and age, using `getline` for the name, and print a greeting. Handle the buffer correctly.
3. Ask for a number until the user enters a valid one, using a loop and a stream check.

## Task

Do [Task 6](../tasks/task6.md) - a small survey program that reads mixed input cleanly.
