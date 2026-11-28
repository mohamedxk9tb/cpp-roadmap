# Task 11 - Student Record Manager

Related note: [11 - Enums & Structs](../notes/11-enums-structs.md)

## Goal

Store three students as structs, each with a status enum, and print the one with the highest GPA.

## Steps

1. Create `task11.cpp`.
2. Define `enum class Status { Active, Graduated, Suspended };` and a `Student` struct with name, age, GPA, and status.
3. Create an array of three students with different GPAs and statuses.
4. Loop through the array, track the student with the highest GPA, and print their name, GPA, and status in words, not numbers.
5. Use a small function to turn a `Status` into a string like "Active".

## Check yourself

- Does the status print as a word, not as 0, 1, or 2?
- Did you remember the semicolon after the struct?
- Are all struct members initialised, either by defaults or in braces?
