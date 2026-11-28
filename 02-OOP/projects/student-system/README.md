# Student System

A small student record system. It shows encapsulation in a real program: the GPA is private, and the only way to change it is a setter that checks the value first.

## What it does

- Stores students with a name, an ID, and a GPA.
- Rejects a GPA outside 0.0 to 4.0.
- Prints all students and finds the one with the highest GPA.
- Uses a `std::vector<Student>` so the list can grow.

## Files

- `Student.h` - the class declaration.
- `Student.cpp` - the member function definitions.
- `main.cpp` - creates three students, tries an invalid GPA, and prints the top student.

## Build and run

```bash
g++ -std=c++20 -Wall -Wextra -o /tmp/student-system main.cpp Student.cpp
/tmp/student-system
```

Expected output:

```
All students:
ID 101 | Sara Ahmed | GPA 3.7
ID 102 | Omar Ali | GPA 3.2
ID 103 | Mona Hassan | GPA 3.9

Trying to set an invalid GPA for Omar:
Rejected: GPA must be between 0.0 and 4.0.

Top student (highest GPA):
ID 103 | Mona Hassan | GPA 3.9

Final list:
ID 101 | Sara Ahmed | GPA 3.7
ID 102 | Omar Ali | GPA 3.5
ID 103 | Mona Hassan | GPA 3.9
```

## Ideas to extend it

- Add a search by ID.
- Add a function that returns the average GPA.
- Save the students to a file and load them back.
- Sort the list by GPA before printing.
