# Task 2 - Grade Checker

Related note: [02 - If / Else](../notes/02-if-else.md)

## Goal

Ask the user for a score from 0 to 100 and print the right grade, with a clear error when the score is out of range.

## Steps

1. Create `task2.cpp`.
2. Read an `int` score from the user.
3. If the score is below 0 or above 100, print an error and exit.
4. Otherwise use an `else if` chain: 90+ is A, 80+ is B, 70+ is C, 60+ is D, below 60 is F.
5. Test it with 100, 90, 89, 60, 59, 0, -5, and 105.

## Check yourself

- Does 89 give B and 90 give A?
- Does -5 print an error instead of a grade?
- Did you use `==` for comparisons and `=` only for assignment?
- Are all branches inside braces?
