# Task 6 - Survey Program

Related note: [06 - Input / Output](../notes/06-input-output.md)

## Goal

Build a tiny survey that reads a full name, an age, and a favourite number, without the input buffer eating any of it.

## Steps

1. Create `task6.cpp`.
2. Read the full name with `std::getline`, so spaces work.
3. Read the age and favourite number with `std::cin`.
4. Check that both numbers read correctly. If not, print an error and exit with code 1.
5. Print a summary sentence, and print the favourite number with two decimal places as a `double`.

## Check yourself

- Does "Sara Ahmed" survive as one name?
- If you type a letter where the age belongs, does the program complain instead of printing garbage?
- Did you handle the newline left behind when you mix `getline` and `cin >>`?
