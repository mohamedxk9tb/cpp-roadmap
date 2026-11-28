# 04 - Arrays

## A real-life hook

A class list. You do not create a separate variable for every student, `student1`, `student2`, all the way to `student40`. You make one list and pick a student by position.

An array is that list. One name, many boxes in a row, each reached by its index. The first box is at index 0, not 1, and that single fact causes more beginner bugs than almost anything else in C++.

## Declaring and using an array

```cpp
#include <iostream>

int main() {
    int scores[5] = {85, 90, 78, 92, 88};

    std::cout << "First score: " << scores[0] << "\n";
    std::cout << "Third score: " << scores[2] << "\n";

    scores[1] = 95;
    std::cout << "Updated second score: " << scores[1] << "\n";

    std::cout << "All scores: ";
    for (int i = 0; i < 5; ++i) {
        std::cout << scores[i] << " ";
    }
    std::cout << "\n";
    return 0;
}
```

`int scores[5]` reserves five integers side by side. The list in braces fills them in order. `scores[0]` is 85, `scores[4]` is 88. There is no `scores[5]`. That slot does not exist, and reading it gives garbage or crashes. The loop uses `i < 5` for exactly that reason, and it is the pattern you will use a hundred times.

Expected output:

```text
First score: 85
Third score: 78
Updated second score: 95
All scores: 85 95 78 92 88
```

## Size, and what happens when you leave it out

You can let the compiler count for you when you initialise on the same line.

```cpp
#include <iostream>

int main() {
    int marks[] = {10, 20, 30};
    std::cout << "Size in elements is 3, but let us check bytes: ";
    std::cout << sizeof(marks) / sizeof(marks[0]) << "\n";

    double temperatures[7] = {0.0};
    std::cout << "First temperature: " << temperatures[0] << "\n";
    std::cout << "Last temperature: " << temperatures[6] << "\n";
    return 0;
}
```

`sizeof(marks) / sizeof(marks[0])` is the old-school way to get the element count. It works only on a real array in the same scope, not on a pointer, which is a trap you will meet in note 08. `double temperatures[7] = {0.0};` sets the first element to 0 and the rest to 0 too. Uninitialised local arrays hold garbage, so initialise them.

Expected output:

```text
Size in elements is 3, but let us check bytes: 3
First temperature: 0
Last temperature: 0
```

## Two-dimensional arrays

A table needs rows and columns. A 2D array is an array of arrays.

```cpp
#include <iostream>

int main() {
    int grid[2][3] = {{1, 2, 3}, {4, 5, 6}};

    for (int row = 0; row < 2; ++row) {
        for (int col = 0; col < 3; ++col) {
            std::cout << grid[row][col] << " ";
        }
        std::cout << "\n";
    }
    return 0;
}
```

`grid[0][2]` is 3. `grid[1][0]` is 4. The outer loop picks the row, the inner loop walks across the columns, and the newline after each row keeps the table shape on screen.

Expected output:

```text
1 2 3
4 5 6
```

## Flow

```mermaid
flowchart LR
    A[scores array] --> B["[0] = 85"]
    A --> C["[1] = 90"]
    A --> D["[2] = 78"]
    A --> E["[3] = 92"]
    A --> F["[4] = 88"]
    G[Index 5] --> H[Does not exist<br/>out of bounds]
```

## Common mistakes

**Index 1 thinking.** The first element is 0, the last is size minus 1. Writing `for (int i = 1; i <= 5; ++i)` on a 5-element array skips the first element and reads past the end. Both are wrong, and the second one can crash.

**Out of bounds access.** C++ does not check your index at runtime for plain arrays. `scores[10]` compiles fine and reads whatever memory sits there. That is not a friendly error message. It is silent corruption. Stay inside the range.

**Forgetting the size when passing arrays to functions.** An array passed to a function loses its size information. You have to pass the size as a separate argument. Note 05 shows that pattern, and it trips everyone the first time.

**Assuming arrays grow.** They do not. A 5-element array stays 5 elements. If you need a list that grows, that is what `std::vector` is for, and you will meet it after this section.

## Thinking questions

- Why does C++ start indexing at 0? Think about the address maths, even if you cannot prove it yet.
- What would happen if you printed `scores[5]` ten times in a row? Would it print the same garbage each time?
- When is a 2D array the right choice, and when would two separate 1D arrays be simpler?

## Practice

1. Store 7 daily temperatures, print the average and the hottest day.
2. Reverse an array of 5 numbers in place and print the result.
3. Make a 3 by 3 grid, fill it with numbers 1 to 9, and print the sum of each row.

## Task

Do [Task 4](../tasks/task4.md) - a small marks analyser using arrays and loops.
