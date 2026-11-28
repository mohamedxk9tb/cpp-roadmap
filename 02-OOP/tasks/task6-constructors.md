# Task 6 - Constructors

Related note: [06 - Constructors](../notes/06-constructors.md)

## Goal

Control how objects are born. Write a class with three constructors and watch each one run.

## Steps

1. Write a `Movie` class with private `title`, `director`, and `year`.
2. Add a default constructor that sets the title to "Untitled", the director to "Unknown", and the year to 0, and prints a line so you can see it run.
3. Add a parameterized constructor that takes all three and fixes a negative year to 0.
4. Add a copy constructor that copies all three and prints `Copied: <title>`.
5. In `main`, create one movie with each constructor, including `Movie copy = original;`, and print all three.

## Check yourself

- Each constructor prints its own message, so you can see which one ran.
- The copy prints `Copied: ...` exactly once for the copy line.
- The initializer list sets the members, not assignments in the body.
- You can explain why `Movie copy = original;` calls the copy constructor and not the assignment operator.
