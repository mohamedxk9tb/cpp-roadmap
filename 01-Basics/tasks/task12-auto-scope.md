# Task 12 - Scope Detective

Related note: [12 - Auto, Scope & Lifetime](../notes/12-auto-scope-lifetime.md)

## Goal

Find and fix three scope and lifetime bugs in a short program, and explain each fix in a comment.

## Steps

1. Create `task12.cpp` and write a program that declares a variable inside an `if` block, then tries to use it after the block. Compile it, read the error, and fix it by moving the declaration out.
2. Add a second variable with the same name in a nested block. Print both values and note in a comment which one shadows which.
3. Use `auto` in a range loop over a `std::vector<std::string>` of three names, printing each name and its length.
4. Add a `constexpr int` for a fixed limit and a `const int` for a value read from the user, and print both.

## Check yourself

- Does the fixed program compile with `-Wall -Wextra` and no warnings?
- Can you point at each variable and say where it is born and where it dies?
- Did `auto` hide anything a reader would need to know?
- Is there a global variable? If so, can you remove it and pass the value instead?
