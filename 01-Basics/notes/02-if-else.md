# 02 - If / Else

## A real-life hook

You check the weather before you leave the house. If it is raining, you take an umbrella. Otherwise you do not. You do not take the umbrella "just in case" every single day. You decide based on a condition.

Programs do the same thing, thousands of times a second. `if` is how a program makes a decision. Without it, every program would do the exact same steps in the exact same order, no matter what the user typed.

## The basic shape

```cpp
#include <iostream>

int main() {
    int age = 19;

    if (age >= 18) {
        std::cout << "You are an adult.\n";
    } else {
        std::cout << "You are under 18.\n";
    }
    return 0;
}
```

Line by line: `if (age >= 18)` asks a yes-or-no question. `>=` means greater than or equal to. If the answer is true, the first block runs. If it is false, the `else` block runs instead. Only one of them runs, never both. Braces group the lines that belong together.

Expected output:

```text
You are an adult.
```

Change `age` to 16 and run it again. The output flips. Same code, different path. That is the whole idea.

## Comparison operators

| Operator | Meaning | Example, true when |
|----------|---------|--------------------|
| `==` | Equal to | `5 == 5` |
| `!=` | Not equal to | `5 != 3` |
| `>` | Greater than | `7 > 4` |
| `<` | Less than | `2 < 9` |
| `>=` | Greater than or equal to | `5 >= 5` |
| `<=` | Less than or equal to | `3 <= 4` |

The one that bites everyone is `==` versus `=`. One equals sign assigns a value. Two compare. Writing `if (age = 18)` sets age to 18 and is almost always true, so your program happily takes the wrong branch and you wonder why. The compiler warns about this with `-Wall`. Read the warning.

## Chaining decisions with else if

Real decisions have more than two answers. A grade is not just pass or fail.

```cpp
#include <iostream>

int main() {
    int score = 82;

    if (score >= 90) {
        std::cout << "Grade A\n";
    } else if (score >= 80) {
        std::cout << "Grade B\n";
    } else if (score >= 70) {
        std::cout << "Grade C\n";
    } else if (score >= 60) {
        std::cout << "Grade D\n";
    } else {
        std::cout << "Grade F\n";
    }
    return 0;
}
```

C++ checks from the top and stops at the first true branch. Order matters. If you put `score >= 60` first, everyone with 82 would get a D, because 82 is also greater than 60. Put the strictest check first. Expected output here is `Grade B`.

## Combining conditions

Sometimes one question is not enough. You need "this AND that" or "this OR that".

```cpp
#include <iostream>

int main() {
    int age = 20;
    bool hasTicket = true;

    if (age >= 18 && hasTicket) {
        std::cout << "You can enter.\n";
    }

    if (age < 18 || hasTicket) {
        std::cout << "At least one condition is true.\n";
    }

    if (!hasTicket) {
        std::cout << "No ticket.\n";
    } else {
        std::cout << "Ticket found.\n";
    }
    return 0;
}
```

`&&` means AND, both sides must be true. `||` means OR, at least one side must be true. `!` flips a value, true becomes false. The second `if` here is true because `hasTicket` is true, even though `age < 18` is false. Expected output:

```text
You can enter.
At least one condition is true.
Ticket found.
```

## Switch, for when one variable has many values

If you are checking the same variable against a list of exact values, `switch` reads cleaner than a long `else if` chain.

```cpp
#include <iostream>

int main() {
    int day = 3;

    switch (day) {
        case 1:
            std::cout << "Monday\n";
            break;
        case 2:
            std::cout << "Tuesday\n";
            break;
        case 3:
            std::cout << "Wednesday\n";
            break;
        default:
            std::cout << "Some other day\n";
            break;
    }
    return 0;
}
```

Each `case` is one value. `break` stops the switch. Forget `break` and execution falls through into the next case, printing two days. That fall-through is sometimes used on purpose, but as a beginner treat a missing `break` as a bug until you know otherwise. `default` runs when nothing matches.

Expected output:

```text
Wednesday
```

## Flow

```mermaid
flowchart TD
    A[Start] --> B{score >= 90?}
    B -- Yes --> C[Print Grade A]
    B -- No --> D{score >= 80?}
    D -- Yes --> E[Print Grade B]
    D -- No --> F{score >= 70?}
    F -- Yes --> G[Print Grade C]
    F -- No --> H[Print Grade F]
    C --> I[End]
    E --> I
    G --> I
    H --> I
```

## Common mistakes

**`=` instead of `==`.** Already said, but it deserves repeating because you will do it at least once. Everyone does.

**Missing braces.** `if (x > 0) std::cout << "a\n"; std::cout << "b\n";` prints `b` always, because only the first line belongs to the `if` without braces. Always use braces, even for one line. Future-you will thank present-you.

**Wrong order in else if chains.** Strictest first, loosest last. Test with a value near the boundary, like 89 and 90, not just 50.

**Comparing floating point numbers with `==`.** `0.1 + 0.2 == 0.3` is false in most systems because of how decimals are stored. Compare with a small tolerance instead, or avoid exact equality on doubles.

## Thinking questions

- What happens if you remove every `break` from the switch example? Run it and trace the output.
- Why is `if (age >= 18 && hasTicket)` safer than two nested `if` statements here? When would nesting be better?
- Can you rewrite the grade chain with a `switch`? What makes it awkward?

## Practice

1. Ask the user for a number and print whether it is positive, negative, or zero.
2. Ask for a year and check if it is a leap year. Remember the 400 and 100 rules.
3. Build a tiny menu: 1 prints "Hello", 2 prints the current year, 3 quits. Use a `switch`.

## Task

Do [Task 2](../tasks/task2.md) - a grade checker with input validation.
