# Task 1 - Classes

Related note: [01 - Classes and Objects](../notes/01-classes.md)

## Goal

Build a `Car` class from scratch, create two cars, and print them. The point is to feel the difference between the class (the blueprint) and the objects (the real cars).

## Steps

1. Create a file called `car.cpp` in a scratch folder.
2. Write a `Car` class with public members `brand` (string), `year` (int), and `price` (double).
3. Add a member function `print()` that prints all three in one line.
4. In `main`, create two cars with different values and call `print()` on each.
5. Change one car's price after creating it and print it again. Check that the other car did not change.

## Check yourself

- Both cars print with their own values.
- Changing one car leaves the other untouched.
- The code compiles clean with `g++ -std=c++20 -Wall -Wextra -o /tmp/car car.cpp`.
- You can explain, in one sentence, why `Car` is not an object and `car1` is.
