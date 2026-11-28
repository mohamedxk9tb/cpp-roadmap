# Task 10 - Average Calculator That Gets Casting Right

Related note: [10 - Type Casting](../notes/10-type-casting.md)

## Goal

Read three integer marks, print the average as a decimal with two places, and show what goes wrong if you cast too late.

## Steps

1. Create `task10.cpp`.
2. Read three `int` marks.
3. Print the wrong average first, using plain integer division, with a label that says it is wrong.
4. Print the right average using `static_cast<double>` on the total before dividing, formatted to two decimal places.
5. Add a comment explaining why casting after the division does not fix it.

## Check yourself

- Do 80, 90, and 70 give 80.00, not 80?
- Does the wrong version print a whole number for the same input?
- Did you use `static_cast`, not a C-style cast?
