# 05 - Functions

## A real-life hook

You do not rebuild a calculator every time you need to add two numbers. You pick it up, press the buttons, and get the answer. The calculator is one tool you reuse.

A function is the same idea. You write a block of code once, give it a name, and call it whenever you need that job done. My first programs were one giant `main` function, 200 lines long, and finding a bug in the middle felt like searching a messy room. Functions are how you tidy the room into labelled boxes.

## The shape of a function

```cpp
#include <iostream>

int add(int a, int b) {
    return a + b;
}

int main() {
    int result = add(4, 6);
    std::cout << "4 + 6 = " << result << "\n";
    std::cout << "10 + 20 = " << add(10, 20) << "\n";
    return 0;
}
```

`int add(int a, int b)` says three things. The first `int` is the return type, what the function hands back. `add` is the name. `(int a, int b)` lists the parameters, the inputs it needs. Inside, `return a + b;` sends the answer back and ends the function. In `main`, `add(4, 6)` is a call. The values 4 and 6 are arguments. They land in `a` and `b`, the function adds them, and 10 comes back into `result`.

Expected output:

```text
4 + 6 = 10
10 + 20 = 30
```

## Void functions

Not every function returns a value. Some just do something, like printing a line.

```cpp
#include <iostream>

void greet(const std::string& name) {
    std::cout << "Hello, " << name << "!\n";
}

void printLine() {
    std::cout << "--------------------\n";
}

int main() {
    printLine();
    greet("Sara");
    greet("Omar");
    printLine();
    return 0;
}
```

`void` means "returns nothing", so there is no `return` value. Do not write `return 5;` in a void function. The `const std::string&` in `greet` is a reference, which note 09 explains in full. For now, read it as "take the string without copying it, and do not change it". That is efficient and safe.

Expected output:

```text
--------------------
Hello, Sara!
Hello, Omar!
--------------------
```

## Parameters, scope, and why functions help

Variables created inside a function belong to that function. They are born when the function starts and die when it returns. `main` cannot see `a` and `b` from `add`, and `add` cannot see `result` from `main`. That separation is a feature, not a limitation. It stops one part of the program from accidentally breaking another.

```cpp
#include <iostream>

int square(int n) {
    return n * n;
}

int main() {
    int value = 5;
    std::cout << "Square of " << value << " is " << square(value) << "\n";
    std::cout << "Value is still " << value << "\n";
    return 0;
}
```

`square` gets a copy of `value`. Changing `n` inside `square` would not touch `value` in `main`. Passing by value is the default, and it keeps functions predictable.

Expected output:

```text
Square of 5 is 25
Value is still 5
```

## Declaration before use

C++ reads top to bottom. If `main` calls a function defined below it, the compiler complains that it does not know the name yet. Fix it with a declaration, also called a prototype, above `main`, and keep the full definition below.

```cpp
#include <iostream>

int multiply(int a, int b);

int main() {
    std::cout << multiply(3, 7) << "\n";
    return 0;
}

int multiply(int a, int b) {
    return a * b;
}
```

Expected output: `21`. In small files, just define functions above `main` and skip the prototype. In bigger projects, prototypes live in header files, and you will see that pattern soon enough.

## Flow

```mermaid
flowchart TD
    A[main calls add 4, 6] --> B[add receives a=4, b=6]
    B --> C[return 4 + 6]
    C --> D[main gets 10]
    D --> E[Print result]
```

## Common mistakes

**Forgetting the return type or the return statement.** A function declared `int` that reaches the end without returning a value is undefined behaviour. The compiler warns you. Listen.

**Mixing up parameters and arguments.** Parameters are the names in the definition. Arguments are the values in the call. Same idea, different side of the call.

**One giant main.** If `main` is over 50 lines, split it. A function should do one job and do it well. `calculateAverage`, `printMenu`, `readScores` are good names. `doStuff` is not.

**Passing an array without its size.** Arrays decay to pointers when passed, so the function cannot know how long they are. Pass the size too: `void printScores(const int scores[], int size)`.

## Thinking questions

- Why is a copy of the argument safer than sharing the original? When would you actually want to share it?
- What should a function return when the job has no answer, like printing a menu?
- How would you split the calculator project into functions? Name each one and its job.

## Practice

1. Write `isEven(int n)` returning `bool`, and use it to print all even numbers from 1 to 20.
2. Write `maxOfThree(int a, int b, int c)` and test it with a few sets of values.
3. Write a function that takes an array and its size and returns the average as a `double`. Watch out for integer division.

## Task

Do [Task 5](../tasks/task5.md) - refactor a long `main` into small functions.
