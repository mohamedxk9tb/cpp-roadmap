# 01 - Arrays

## The hook

Think about a row of lockers in a school hallway. Locker 0, locker 1, locker 2, all in a straight line, all the same size. If someone tells you "your bag is in locker 7", you walk straight to locker 7. You do not open lockers 0 to 6 first. That is an array.

An array is a bunch of elements of the same type, sitting next to each other in memory, one after another, no gaps. That boring layout is exactly why arrays are so fast to read.

![Array layout](../../assets/ds/array.svg)

## How it actually works

When you write `int scores[5]`, the computer reserves five integers in a row. It remembers where the first one starts. To reach element `i`, it just does `start + i * size_of(int)`. One multiplication, one addition, done. That is why `scores[3]` is O(1). The computer does not search. It calculates.

The catch is the size is fixed once you create it. You cannot grow a plain C-style array later. And inserting in the middle means shifting everything after it one place to the right, which gets expensive fast.

Here is the question I want you to sit with for a second. If arrays are so fast to read, why would anyone ever use anything else? Keep that in mind while you read the next few notes. The answer shows up in the linked list note.

## Code walkthrough

```cpp
#include <iostream>

int main() {
    int scores[5] = {88, 92, 75, 91, 64};

    // Print every element with its index.
    for (int i = 0; i < 5; ++i) {
        std::cout << "scores[" << i << "] = " << scores[i] << '\n';
    }

    // Change one value. Indexing is direct, no searching.
    scores[2] = 80;
    std::cout << "After update, scores[2] = " << scores[2] << '\n';

    // Sum them all.
    int total = 0;
    for (int value : scores) {
        total += value;
    }
    std::cout << "Average = " << total / 5 << '\n';
    return 0;
}
```

Line by line: we include `<iostream>` for printing. We declare `scores` with five values, so the compiler knows the size. The first loop walks index 0 to 4 and prints each element, which shows you indexing in action. Then `scores[2] = 80` overwrites the third element directly. The range-based for loop adds everything up, and the last line prints the integer average.

Expected output:

```text
scores[0] = 88
scores[1] = 92
scores[2] = 75
scores[3] = 91
scores[4] = 64
After update, scores[2] = 80
Average = 83
```

Wait, why 83 and not 83.4? Because `total / 5` is integer division. That is not an array bug, it is a classic C++ trap, and I fell for it in my first lab. Use `total / 5.0` if you want the decimal.

```mermaid
flowchart LR
    A["scores[0] = 88"] --> B["scores[1] = 92"]
    B --> C["scores[2] = 75"]
    C --> D["scores[3] = 91"]
    D --> E["scores[4] = 64"]
```

## Common mistakes

I made all of these, some more than once.

Reading past the end is the big one. `scores[5]` compiles fine and then reads whatever garbage sits after the array. C++ does not check bounds for plain arrays. It trusts you, and that trust is dangerous. I once printed a "score" of -858993460 and spent an hour blaming my logic before I realised I was one index too far.

Forgetting the size is another. A plain array does not remember how long it is. If you pass it to a function, it decays to a pointer and the size is gone. Pass the size along, or use `std::array` or `std::vector` when the size matters.

And do not mix up `=` and `==` inside a search loop. `if (scores[i] = 92)` assigns 92 and is always true. The compiler warns you if you turn warnings on. Turn warnings on.

## Practice

1. Write a program that reads 10 temperatures and prints the highest and lowest.
2. Reverse an array in place, without making a second array. Think about swapping from both ends towards the middle.
3. Search for a value and print its index, or -1 if it is not there. Then ask yourself what happens if the value appears twice.

## Task

Do [Task 1 - Array toolkit](../tasks/task1.md). You will build search, sort, insert and delete on a dynamic array you manage yourself.
