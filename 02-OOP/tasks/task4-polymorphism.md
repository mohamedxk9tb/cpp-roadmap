# Task 4 - Polymorphism

Related note: [04 - Polymorphism](../notes/04-polymorphism.md)

## Goal

Make one function work for many shapes. Add a shape, change nothing in the loop, and watch it just work.

## Steps

1. Copy the `Shape`, `Circle`, and `Rectangle` example from note 04 into a file.
2. Run it and check the areas are right.
3. Add a `Triangle` class with base and height, override `area()` and `name()`, and add one triangle to the vector in `main`.
4. Remove `virtual` from `area()` in the base class, run it again, and write down what changed. Then put `virtual` back.
5. Change `printArea` to take a `Shape` by value, run it, and write down what happened. Then change it back to a reference.

## Check yourself

- The triangle prints its real area through the same loop, with no changes to the loop.
- You can explain why the version without `virtual` printed the wrong areas.
- You can explain what slicing did when the parameter was passed by value.
- The base class has a virtual destructor.
