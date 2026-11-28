# Array Toolkit

A hand-rolled dynamic array, built from scratch in C++20. No `std::vector` inside, no wrapping the standard library and calling it a day. This project manages its own memory, grows by doubling, and shows you exactly why inserting in the middle of an array costs O(n).

## What it does

- Push values at the back, with automatic growth
- Insert and delete at any index, with shifting
- Linear search and binary search
- Bubble sort
- Bounds checking with a clear message instead of a crash

## How to run

```bash
g++ -std=c++20 -Wall -Wextra -o /tmp/array-toolkit main.cpp
/tmp/array-toolkit
```

## Expected output

```text
Initial: [30, 10, 20, 40]
After insert 15 at index 1: [30, 15, 10, 20, 40]
After remove at index 0: [15, 10, 20, 40]
Linear search for 20: index 2
Linear search for 99: index -1
After sort: [10, 15, 20, 40]
Binary search for 20: index 2
Binary search for 99: index -1
Size: 4
```

## How it works

The array starts with capacity 4. When it fills up, `grow()` allocates a new array twice as big, copies everything over, and frees the old one. That doubling is why pushing at the back is amortised O(1): most pushes are cheap, and the occasional expensive copy is spread out over many pushes.

Insert shifts everything after the index one place right. Delete shifts everything after it one place left. That shifting is the O(n) cost from the notes, and you can watch it happen here.

Binary search only works after sorting, so the demo sorts first. If you call it on unsorted data, it will give you a confident wrong answer, which is a good lesson in itself.

## Try it yourself

- Insert at index 0 in a full array and check nothing is lost.
- Delete the last element and check the size.
- Change the growth factor from 2 to 1.5 and think about what changes.
