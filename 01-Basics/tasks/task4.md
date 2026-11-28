# Task 4 - Marks Analyser

Related note: [04 - Arrays](../notes/04-arrays.md)

## Goal

Store 5 marks in an array, then print the total, the average, the highest mark, and the lowest mark.

## Steps

1. Create `task4.cpp` with `int marks[5] = {78, 92, 85, 64, 90};`
2. Use a loop to add them up. Do not add them by hand in five separate lines.
3. Compute the average as a `double`. Remember the casting lesson.
4. Walk the array once more to find the highest and lowest values.
5. Print all four results with labels.

## Check yourself

- Is the average a decimal, like 81.8, not 81?
- Did your loop use `i < 5`, not `i <= 5`?
- What happens if you change one mark in the array? Do all four results update?
