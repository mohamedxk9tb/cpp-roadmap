# 03 - Loops

## A real-life hook

Imagine a teacher marking 200 exam papers by hand, writing the same "checked" note on each one. Nobody does that by rewriting the instruction 200 times. You do it once and repeat it.

Loops are that idea in code. Write the body once, tell C++ how many times to repeat it or when to stop, and let the machine do the boring repetition. The first time I used a loop to print numbers 1 to 100, I felt like I had cheated. Three lines did the work of a hundred.

![Loop flow](../../assets/basics/loop.gif)

## The for loop

Use `for` when you know how many times you want to repeat, or when you are counting through something.

```cpp
#include <iostream>

int main() {
    for (int i = 1; i <= 5; ++i) {
        std::cout << "Count: " << i << "\n";
    }
    return 0;
}
```

Three parts sit inside the parentheses, separated by semicolons. `int i = 1` runs once at the start and creates the counter. `i <= 5` is checked before every round, and the loop stops the moment it is false. `++i` runs after every round and moves the counter forward. The body prints the current count.

Expected output:

```text
Count: 1
Count: 2
Count: 3
Count: 4
Count: 5
```

A classic off-by-one error lives here. `i < 5` gives you 1 to 4. `i <= 5` gives you 1 to 5. `i = 0; i < 5` gives you five rounds numbered 0 to 4. Decide which one you want before you write the condition, and test the edges.

## The while loop

Use `while` when you do not know how many rounds you need, only when to stop.

```cpp
#include <iostream>

int main() {
    int number = 1;

    while (number <= 5) {
        std::cout << "Number: " << number << "\n";
        ++number;
    }
    return 0;
}
```

The condition is checked before each round. If it starts false, the body runs zero times. The danger is forgetting `++number` inside the body. Then the condition never changes and the loop runs forever. If your program suddenly hangs and prints the same line nonstop, you probably have an infinite loop. Ctrl+C stops it in the terminal, then go and find the missing update.

Expected output is the same 1 to 5 list as the `for` example.

## The do-while loop

`do-while` is the odd one out. It runs the body first, then checks the condition. So it always runs at least once.

```cpp
#include <iostream>

int main() {
    int choice = 0;

    do {
        std::cout << "Enter a number from 1 to 3: ";
        std::cin >> choice;
    } while (choice < 1 || choice > 3);

    std::cout << "You picked " << choice << ".\n";
    return 0;
}
```

This shape is perfect for menus and input validation. Ask once, keep asking while the answer is wrong. Try entering 9, then 0, then 2. The loop only lets you out on a valid choice.

Sample run:

```text
Enter a number from 1 to 3: 9
Enter a number from 1 to 3: 2
You picked 2.
```

## Break and continue

`break` jumps out of the loop immediately. `continue` skips the rest of the current round and starts the next one.

```cpp
#include <iostream>

int main() {
    for (int i = 1; i <= 10; ++i) {
        if (i == 3) {
            continue;
        }
        if (i == 8) {
            break;
        }
        std::cout << i << " ";
    }
    std::cout << "\n";
    return 0;
}
```

`continue` skips printing 3. `break` stops everything when `i` reaches 8, so 8, 9 and 10 never print. Expected output:

```text
1 2 4 5 6 7
```

Use them sparingly. A loop full of breaks is hard to follow. Sometimes a cleaner condition does the same job.

## Nested loops

A loop inside a loop. The inner loop finishes fully for every single round of the outer loop.

```cpp
#include <iostream>

int main() {
    for (int row = 1; row <= 3; ++row) {
        for (int col = 1; col <= 3; ++col) {
            std::cout << row << "," << col << "  ";
        }
        std::cout << "\n";
    }
    return 0;
}
```

Expected output:

```text
1,1  1,2  1,3
2,1  2,2  2,3
3,1  3,2  3,3
```

Nested loops are how you print tables, grids, and patterns. They are also how a simple program gets slow fast, because 100 times 100 is 10,000 rounds. Keep that in mind when the numbers grow.

## Flow

```mermaid
flowchart TD
    A[Start: i = 1] --> B{i <= 5?}
    B -- Yes --> C[Print i]
    C --> D[i = i + 1]
    D --> B
    B -- No --> E[End]
```

## Common mistakes

**The infinite loop.** Forgetting to update the counter in a `while` loop. Always ask: what changes each round, and does it move toward the exit?

**Off by one.** `<` versus `<=`, starting at 0 versus 1. Print the first and last values when you test, not just the middle.

**Semicolon after the loop header.** `for (int i = 0; i < 5; ++i); { std::cout << i; }` looks fine and does nothing five times, then tries to use `i` outside its scope. That stray semicolon is a silent killer.

**Modifying the loop variable inside the body in a confusing way.** If `i` changes in two places, nobody can trace the loop. Keep the update in the header for `for` loops.

## Thinking questions

- When would you pick `while` over `for`, even if you could count the rounds?
- Why does `do-while` fit input validation better than `while`?
- How many times does the inner loop run in total if the outer loop runs 4 times and the inner runs 6 times each round?

## Practice

1. Print the even numbers from 2 to 20 with a `for` loop.
2. Keep asking the user for numbers and add them up until they enter 0, then print the total.
3. Print a right triangle of stars with 5 rows using nested loops.

## Task

Do [Task 3](../tasks/task3.md) - a number guessing loop with a limited number of tries.
