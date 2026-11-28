# Task 3 - Inheritance

Related note: [03 - Inheritance](../notes/03-inheritance.md)

## Goal

Build a small university hierarchy: `Person`, `Student`, and `Professor`. Reuse the shared fields instead of copying them into every class.

## Steps

1. Write a `Person` class with protected `name` and `email`, a constructor, and an `introduce()` function.
2. Write a `Student` class that inherits publicly from `Person` and adds a `gpa`.
3. Write a `Professor` class that inherits publicly from `Person` and adds a `department`.
4. In `main`, create one student and one professor, call `introduce()` on both, and print the extra field for each.
5. Try calling a student-only function on the professor object. Read the error and delete the line.

## Check yourself

- `name` and `email` are written once, in `Person`, not repeated in the children.
- Both derived constructors call the base constructor in the initializer list.
- The inheritance is `public`, written out explicitly.
- You can say, in one sentence, why a professor is a person but a student is not a professor.
