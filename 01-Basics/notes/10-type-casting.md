# 10 - Type Casting

## A real-life hook

You have a jug that holds two litres and a glass that holds 250 millilitres. Pouring from the jug into the glass loses water. Pouring from the glass into the jug loses nothing. Types work the same way. Going from a small type to a big type is safe. Going from a big type to a small type can lose information, and C++ will let you do it if you ask clearly.

Casting is telling the compiler: I know what type this is, treat it as that other type for a moment. Done carelessly, it hides bugs. Done clearly, it fixes the integer division problem from note 01 and a dozen others like it.

## Implicit conversion, the quiet kind

C++ converts some types for you without asking. A small integer fits into a double, so it just works.

```cpp
#include <iostream>

int main() {
    int count = 5;
    double price = count;
    std::cout << "price: " << price << "\n";

    double pi = 3.99;
    int rounded = pi;
    std::cout << "rounded: " << rounded << "\n";
    return 0;
}
```

`double price = count;` is safe, 5 becomes 5.0. `int rounded = pi;` compiles but chops 3.99 down to 3, and with `-Wall -Wextra` you get a warning about it. That warning is the compiler telling you that you might be losing something. I ignored warnings like that in a lab once, and my average came out wrong for exactly this reason.

Expected output:

```text
price: 5
rounded: 3
```

## The integer division fix

This is the cast you will actually use most in this section.

```cpp
#include <iostream>

int main() {
    int total = 17;
    int students = 5;

    std::cout << "Wrong average: " << total / students << "\n";
    std::cout << "Right average: " << static_cast<double>(total) / students << "\n";
    return 0;
}
```

`total / students` is integer division, so it gives 3. `static_cast<double>(total)` turns 17 into 17.0 before the division, so the whole division becomes floating point and gives 3.4. You only need to cast one side. Casting both works too, but one is enough.

Expected output:

```text
Wrong average: 3
Right average: 3.4
```

## static_cast, the cast you should reach for

`static_cast` is the modern, explicit way to convert between related types. It is checked at compile time, it is easy to search for in a codebase, and it says exactly what you mean.

```cpp
#include <iostream>

int main() {
    double value = 9.7;
    int whole = static_cast<int>(value);
    std::cout << "whole: " << whole << "\n";

    char letter = static_cast<char>(65);
    std::cout << "letter: " << letter << "\n";

    int a = 65;
    char c = static_cast<char>(a);
    std::cout << "c: " << c << "\n";
    return 0;
}
```

`static_cast<int>(9.7)` gives 9. It truncates toward zero, it does not round. `static_cast<char>(65)` gives `A`, because 65 is the character code for A. That mapping is called ASCII, and it is worth learning the codes for digits and capital letters at least.

Expected output:

```text
whole: 9
letter: A
c: A
```

## C-style casts, and why we avoid them

Old C code writes `(int)value` instead of `static_cast<int>(value)`. It works, but it is harder to find when you search, harder to read, and it can do dangerous conversions without complaining. In new C++ code, use `static_cast`. If you see a C-style cast in old code or a tutorial, translate it in your head to `static_cast` and move on.

Other casts exist, `dynamic_cast`, `const_cast`, and `reinterpret_cast`, but you do not need them in this section. `dynamic_cast` belongs to object-oriented programming, and the other two are specialist tools that can break type safety if you misuse them. Knowing they exist is enough for now.

## Flow

```mermaid
flowchart TD
    A["int total = 17"] --> B["static_cast<double>(total)"]
    B --> C["17.0 / 5"]
    C --> D["3.4"]
    E["double 9.7"] --> F["static_cast<int>(9.7)"]
    F --> G["9, fraction lost"]
```

## Common mistakes

**Casting too late.** `static_cast<double>(total / students)` casts the already-wrong integer result. The division happens first, gives 3, then 3 becomes 3.0. Cast before the division, not after.

**Assuming a cast rounds.** It truncates. If you need rounding, add 0.5 before casting a positive number, or use `std::round` from `<cmath>`.

**Casting away a warning instead of fixing the cause.** A cast silences the compiler, which is exactly why it is dangerous. If the compiler warns about a conversion, ask first whether the conversion is really what you want.

**Comparing signed and unsigned.** Mixing `int` and `std::size_t` in a comparison can produce surprises, because the `int` gets converted to unsigned. Keep loop counters and sizes in matching types, or cast deliberately and comment why.

## Thinking questions

- Why is `static_cast<double>(total) / students` correct, but `static_cast<double>(total / students)` wrong? Trace the order of operations.
- When is losing the fraction acceptable, and when is it a bug?
- Why is a cast that is easy to search for better than one that looks like a parenthesis?

## Practice

1. Compute the average of three integers as a `double`, using a cast, and print it with two decimal places.
2. Convert a lowercase letter to uppercase by casting to `int`, subtracting 32, and casting back to `char`. Then try the same thing with a digit character.
3. Store 1000 in an `int`, cast it to `char`, print the result, and explain what happened.

## Task

Do [Task 10](../tasks/task10.md) - an average calculator that gets casting right.
