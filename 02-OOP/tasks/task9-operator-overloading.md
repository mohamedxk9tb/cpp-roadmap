# Task 9 - Operator Overloading

Related note: [09 - Operator Overloading](../notes/09-operator-overloading.md)

## Goal

Make a small class feel like a built-in type. Add two vectors with `+` and print one with `<<`.

## Steps

1. Write a `Vector2D` class with private `x` and `y`, as in note 09.
2. Overload `operator+` so it returns a new vector with added coordinates, and `operator==` so it compares both coordinates.
3. Overload `operator<<` as a friend function so a vector prints as `(x, y)`.
4. In `main`, add two vectors, print the result, and compare a vector with itself and with a different one.
5. Add `operator-` the same way and test it.

## Check yourself

- `a + b` gives the right coordinates and does not change `a` or `b`.
- `cout << a << b` chains correctly, printing both vectors.
- The comparison operators are `const`.
- You can explain why `operator<<` is a friend and not a member.
