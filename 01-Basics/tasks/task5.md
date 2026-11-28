# Task 5 - Refactor into Functions

Related note: [05 - Functions](../notes/05-functions.md)

## Goal

Take a long `main` that does everything and split it into small functions, each with one job.

## Steps

1. Create `task5.cpp` with a program that reads three numbers, prints their sum, average, and largest value, all written inside `main` at first.
2. Now split it: `readNumber`, `sumOfThree`, `averageOfThree`, and `maxOfThree` as separate functions.
3. Keep `main` short. It should call the functions and print the results, nothing else.
4. Compile with `-Wall -Wextra` and test with 10, 20, 30.

## Check yourself

- Is `main` under 20 lines now?
- Does every function have a clear name and one job?
- Are you passing by value where the function only reads, and by reference only where it must change something?
- Would a classmate understand each function from its name alone?
