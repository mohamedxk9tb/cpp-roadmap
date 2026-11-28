# Task 8 - Pointer Swap and Array Walk

Related note: [08 - Pointers](../notes/08-pointers.md)

## Goal

Swap two numbers using pointers, then walk an array using only a pointer, no square-bracket indexing in the loop.

## Steps

1. Create `task8.cpp`.
2. Write `void swapWithPointers(int* a, int* b)` that swaps the two values.
3. In `main`, create `x = 3` and `y = 9`, call the swap with `&x` and `&y`, and print the result.
4. Create `int numbers[5] = {2, 4, 6, 8, 10};` and a pointer to the first element.
5. Loop with the pointer, printing each value and adding it to a total, using `*p` and `p++`.

## Check yourself

- Did the values actually swap in `main`, not just inside the function?
- Did you initialise every pointer before you followed it?
- Is there a `nullptr` check anywhere a pointer could be empty?
- Can you explain, out loud, what `*p` and `p++` each do?
