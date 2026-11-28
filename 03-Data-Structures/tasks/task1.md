# Task 1 - Array Toolkit

## Goal

Build a small toolkit that manages a dynamic array by hand: search, sort, insert and delete. You will feel, in your own code, why inserting in the middle of an array costs O(n).

## Steps

1. Create a class that owns a dynamic array with a size and a capacity. Grow it by doubling when it fills up.
2. Add a function to insert a value at a given index. Shift the elements after it one place right.
3. Add a function to delete a value at a given index. Shift the elements after it one place left.
4. Add linear search and binary search. Binary search only works on a sorted array, so sort first.
5. Add a simple sort, bubble sort or selection sort, and print the array before and after.
6. Write a small menu in `main` so you can test each operation by hand.

## Check yourself

- Inserting at index 0 in a full array works, and nothing is lost.
- Deleting the last element works, and the size drops by one.
- Binary search on a sorted array finds a value that exists and reports -1 for one that does not.
- Running the program twice gives the same output, and there are no memory leaks. Every `new[]` has a matching `delete[]`.

Related note: [01 - Arrays](../notes/01-arrays.md). Related project: [array-toolkit](../projects/array-toolkit/).
