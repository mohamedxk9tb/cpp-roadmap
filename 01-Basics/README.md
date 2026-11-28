# 01 - Basics

Welcome. This is where C++ stops looking scary and starts making sense.

I wrote these notes the way I wish someone had explained them to me in first year. Not a textbook dump. Short stories, code you can actually run, and the mistakes I made myself so you can skip them. If you have never written C++ before, start at the top and go in order. If you already know a bit of Python or Java, you will still want to read the pointers and references notes carefully. That is where most people trip.

## How to use this section

1. Read one note at a time. Do not skim five notes in one night.
2. Type the code yourself. Copy-paste feels fast and teaches nothing.
3. Do the task linked at the end of each note before you move on.
4. When you finish all 13 notes, try the exam, then the problems, then build the four small projects.

You need a compiler. On Linux or macOS, `g++` works. On Windows, install MinGW or use WSL. Every example here compiles with:

```bash
g++ -std=c++20 -Wall -Wextra -o program main.cpp
./program
```

The `-Wall -Wextra` flags matter. They catch sloppy mistakes early, and in this section sloppy mistakes are the whole lesson.

A quick word on style. You will not find the whole standard namespace pulled into a file anywhere in this section. We write `std::cout`, `std::string`, `std::vector` and so on, or we pull in one single name with a line like `using std::cout;` when it really helps readability. Pulling the whole `std` namespace in feels handy for five lines, then it starts clashing with your own function names in a 500-line program. I learned that the hard way in a project where my own `count` function fought the standard one for an afternoon. Prefixing is boring. Boring wins here.

## Table of contents

| # | Note | What you will learn |
|---|------|---------------------|
| 01 | [Variables](notes/01-variables.md) | Types, naming, memory, `const` |
| 02 | [If / Else](notes/02-if-else.md) | Decisions, conditions, `switch` |
| 03 | [Loops](notes/03-loops.md) | `for`, `while`, `do-while`, breaking out |
| 04 | [Arrays](notes/04-arrays.md) | Fixed-size collections, indexing |
| 05 | [Functions](notes/05-functions.md) | Splitting code into reusable pieces |
| 06 | [Input / Output](notes/06-input-output.md) | `cin`, `cout`, formatting, reading lines |
| 07 | [Strings](notes/07-strings.md) | `std::string`, searching, changing text |
| 08 | [Pointers](notes/08-pointers.md) | Addresses, `*`, `&`, `nullptr` |
| 09 | [References](notes/09-references.md) | Aliases, references vs pointers |
| 10 | [Type Casting](notes/10-type-casting.md) | Safe and unsafe conversions |
| 11 | [Enums & Structs](notes/11-enums-structs.md) | Grouping related data |
| 12 | [Auto, Scope & Lifetime](notes/12-auto-scope-lifetime.md) | Type deduction, where variables live and die |
| 13 | [File I/O](notes/13-file-io.md) | Reading and writing files with `fstream` |

## Learning flow

```mermaid
flowchart LR
    A[Variables] --> B[If / Else]
    B --> C[Loops]
    C --> D[Arrays]
    D --> E[Functions]
    E --> F[Input / Output]
    F --> G[Strings]
    G --> H[Pointers]
    H --> I[References]
    I --> J[Type Casting]
    J --> K[Enums & Structs]
    K --> L[Auto, Scope, Lifetime]
    L --> M[File I/O]
    M --> N[Exam + Problems]
    N --> O[Projects]
```

Variables first, because everything else stores something. Decisions and loops next, because programs need to choose and repeat. Arrays and functions let you organise. Input, output and strings make programs talk to people. Pointers and references are the hard middle, so take your time there. Casting, enums and structs tidy up your types. Auto, scope and lifetime answer the "where did my variable go?" questions. File I/O closes the section by letting your programs remember things after they close.

## Tasks

Each note links to a short task. They are small on purpose.

- [Task 1 - Variables](tasks/task1.md)
- [Task 2 - If / Else](tasks/task2.md)
- [Task 3 - Loops](tasks/task3.md)
- [Task 4 - Arrays](tasks/task4.md)
- [Task 5 - Functions](tasks/task5.md)
- [Task 6 - Input / Output](tasks/task6.md)
- [Task 7 - Strings](tasks/task7.md)
- [Task 8 - Pointers](tasks/task8.md)
- [Task 9 - References](tasks/task9.md)
- [Task 10 - Type Casting](tasks/task10.md)
- [Task 11 - Enums & Structs](tasks/task11.md)
- [Task 12 - Auto, Scope & Lifetime](tasks/task12-auto-scope.md)
- [Task 13 - File I/O](tasks/task13-file-io.md)

## Problems

- [Easy problems](problems/easy.md) - 6 problems, warm-up level
- [Medium problems](problems/medium.md) - 6 problems, think a bit harder

Hints are in the problem files. Full solutions are not. That is deliberate. Struggle a little first, then check the exam solutions file for the style we expect, or ask a classmate.

## Exam

- [Exam](exam.md) - 10 multiple choice, 5 short answer, 3 coding tasks, marked out of 100
- [Exam solutions](exam-solutions.md) - full answers and code

## Projects

Build all four. They are small, but each one uses several notes at once, which is the point.

| Project | Folder | What it practices |
|---------|--------|-------------------|
| Calculator | [projects/calculator](projects/calculator/) | Variables, if/else, loops, functions, input |
| Guessing game | [projects/guessing-game](projects/guessing-game/) | Loops, random numbers, input validation |
| Login system | [projects/login-system](projects/login-system/) | Strings, file I/O, structs, loops |
| Binary to decimal | [projects/binary-to-decimal](projects/binary-to-decimal/) | Strings, loops, casting, maths |

## Examples

Runnable versions of the main code from the notes live in [examples/](examples/). Compile any of them the same way:

```bash
g++ -std=c++20 -Wall -Wextra -o /tmp/variables examples/01-variables.cpp
/tmp/variables
```

## Prev / Next

- Prev: none, this is the first section.
- Next: 02 - Object-Oriented Programming (coming after you finish this section).
