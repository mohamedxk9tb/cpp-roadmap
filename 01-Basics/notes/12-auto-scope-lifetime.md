# 12 - Auto, Scope & Lifetime

## A real-life hook

You borrow a library book. It is yours while you have it, and it stops being yours when you return it. Try to read it after returning it and you are out of luck. Variables are the same. They exist in a place, for a time, and then they are gone. Most "my variable disappeared" bugs are scope or lifetime bugs, not typos.

`auto` is a different kind of question. It asks the compiler to figure out the type for you. Used well, it makes code shorter and safer. Used blindly, it hides what is really going on.

## auto and type deduction

```cpp
#include <iostream>
#include <string>
#include <vector>

int main() {
    auto age = 20;
    auto price = 49.99;
    auto name = std::string{"Sara"};
    auto numbers = std::vector<int>{1, 2, 3};

    std::cout << age << ", " << price << ", " << name << "\n";
    std::cout << "Numbers: ";
    for (const auto& n : numbers) {
        std::cout << n << " ";
    }
    std::cout << "\n";
    return 0;
}
```

`auto age = 20;` deduces `int`, because 20 is an integer literal. `auto price = 49.99;` deduces `double`. `auto name = std::string{"Sara"};` is a string, and writing the type out loud here matters, because `auto name = "Sara";` would deduce a C-style character pointer, not a `std::string`, and that is a trap. `const auto& n` in the loop means "look at each element without copying it, and do not change it". That is the pattern you will use for most range loops.

Expected output:

```text
20, 49.99, Sara
Numbers: 1 2 3
```

`auto` does not mean "no type". It means "compiler, work out the type from the value on the right". The variable still has one fixed type, and it cannot change later. `auto x = 5; x = "hello";` will not compile.

## Scope, where a name is visible

Scope is the region of code where a name can be used. Braces draw the borders.

```cpp
#include <iostream>

int globalScore = 100;

void show() {
    int local = 5;
    std::cout << "Inside show, local is " << local << "\n";
    std::cout << "Inside show, global is " << globalScore << "\n";
}

int main() {
    std::cout << "Global is " << globalScore << "\n";

    int x = 10;
    if (x > 5) {
        int y = 20;
        std::cout << "x + y = " << x + y << "\n";
    }

    std::cout << "x is still " << x << "\n";
    show();
    return 0;
}
```

`globalScore` lives outside any function, so every function in the file can see it. `local` lives inside `show` and dies when `show` returns. `y` lives inside the `if` block and dies at its closing brace. Try using `y` after that brace and the compiler says it does not exist. That is not a bug in the compiler. It is scope doing its job.

Expected output:

```text
Global is 100
x + y = 30
x is still 10
Inside show, local is 5
Inside show, global is 100
```

Global variables feel handy. They are also a trap. Any function can change them, so tracking down who changed a global in a big program is painful. Prefer passing values as arguments and returning results. Use globals sparingly, for genuine program-wide constants, and mark those `const`.

## Shadowing, same name, different box

```cpp
#include <iostream>

int main() {
    int value = 1;
    std::cout << "Outer value: " << value << "\n";

    {
        int value = 2;
        std::cout << "Inner value: " << value << "\n";
    }

    std::cout << "Outer value again: " << value << "\n";
    return 0;
}
```

The inner `value` shadows the outer one inside its block. They are two different boxes with the same name. The outer one is untouched. Compilers can warn about shadowing with `-Wshadow`, which is not in `-Wall` by default. I turn it on in bigger projects, because shadowed names cause the kind of bug where the code looks right and the value is wrong.

Expected output:

```text
Outer value: 1
Inner value: 2
Outer value again: 1
```

## Lifetime, when a variable is born and dies

Scope is where a name is visible. Lifetime is how long the storage lives. For local variables they usually line up, but they are not the same idea.

```cpp
#include <iostream>

int main() {
    int count = 0;
    for (int i = 0; i < 3; ++i) {
        count += i;
    }
    std::cout << "count: " << count << "\n";
    return 0;
}
```

The loop counter `i` lives for the whole loop and dies after it. `count` lives for the whole of `main`. Each variable has its own lifetime, drawn by its braces.

A classic lifetime bug is a function that creates a local variable and returns a reference to it. The local is born when the function starts and dies when it returns, so the caller gets a nickname for a dead variable. The compiler warns about that pattern, and you should never write it. Return by value instead. I am describing it here rather than showing it as runnable code, because even writing it down in a test file triggers that warning, and that warning is correct.

## const and constexpr

`const` means "do not change this after it is set". `constexpr` means "work this out at compile time if you can".

```cpp
#include <iostream>

int main() {
    const int maxAttempts = 3;
    constexpr int squareOfFour = 4 * 4;

    std::cout << "Max attempts: " << maxAttempts << "\n";
    std::cout << "Square: " << squareOfFour << "\n";

    constexpr double pi = 3.14159;
    double radius = 2.0;
    std::cout << "Area: " << pi * radius * radius << "\n";
    return 0;
}
```

Use `const` for values set at runtime that should not change. Use `constexpr` for values the compiler can compute before the program even runs. `constexpr` is stricter and lets the compiler do more checking. For a simple constant like pi, either works, but `constexpr` states your intent more clearly.

Expected output:

```text
Max attempts: 3
Square: 16
Area: 12.5664
```

## Flow

```mermaid
flowchart TD
    A[main starts] --> B["int x = 10 born"]
    B --> C["if block: int y = 20 born"]
    C --> D["if block ends: y dies"]
    D --> E["function call: local born"]
    E --> F["function returns: local dies"]
    F --> G["main ends: x dies"]
```

## Common mistakes

**`auto` hiding the real type.** `auto x = getValue();` tells the reader nothing. If the type matters, write it out. `auto` shines for long iterator types and obvious literals, not for mystery return values.

**`auto name = "Sara";` giving a pointer.** String literals are character arrays, not `std::string`. Write `std::string{"Sara"}` or `auto name = std::string{"Sara"};` when you want a real string.

**Using a variable outside its block.** The compiler error says the name was not declared. It was declared, just in a smaller scope. Move the declaration out, or move the use in.

**Returning a reference or pointer to a local.** The local dies, the reference dangles. Return by value instead, or return something that outlives the function.

**Globals everywhere.** A global that five functions change is five places to check when something goes wrong. Pass arguments instead.

## Thinking questions

- What is the difference between scope and lifetime, in one sentence each?
- When does `auto` help readability, and when does it hurt it?
- Why is a shadowed variable dangerous even though the code still compiles?

## Practice

1. Write a program with a global constant, a local variable, and a block-scoped variable, and print each where it is visible. Try to use the block variable outside its block and read the error.
2. Use `auto` in a range loop over a vector of strings, printing each one with its length.
3. Write a function that returns a value, not a reference, and explain in a comment why returning a reference to a local would be wrong.

## Task

Do [Task 12](../tasks/task12-auto-scope.md) - a scope detective exercise.
