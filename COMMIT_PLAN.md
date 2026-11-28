# COMMIT_PLAN.md

How this rewrite goes up to GitHub, one finished piece at a time. Nothing here has been pushed. Every commit below is one thing, finished, named after what it is.

## Before commit 1: unarchive (Mohamed, on github.com)

The repo `mohamedxk9tb/cpp-roadmap` is archived, so nothing can be pushed until it is unarchived. That is a setting on the website, not a commit, and only Mohamed can do it: repo Settings - scroll down - **Unarchive this repository**. Do not push anything before that step, and do not push any commit below without Mohamed saying yes to that batch first.

## How to apply

1. Clone the repo fresh after unarchiving.
2. Copy the files for one commit from `~/workspace/cpp-roadmap-rewrite-clean/` into the clone.
3. Commit with exactly the message shown, review the diff, push.
4. Move to the next commit only after the previous one is up.

No GitHub Actions in this plan, on purpose. This repo is for students.

## The commits, in order

### 0. Setup

| # | Message | Files |
| - | ------- | ----- |
| 1 | `chore: unarchive repo and update standard to C++20` | (GitHub setting, no files - see above) |
| 2 | `docs: redesign main README with banner and C++20` | `README.md`, `LICENSE`, `.gitignore` |
| 3 | `assets: add README banner` | `assets/banner.png` |
| 4 | `assets: add diagrams and GIFs for all three sections` | `assets/basics/*`, `assets/oop/*`, `assets/ds/*`, `assets/README.md` |

### 1. Basics - notes (one commit per note)

| # | Message | Files |
| - | ------- | ----- |
| 5 | `docs: rewrite variables note` | `01-Basics/notes/01-variables.md`, `01-Basics/examples/01-variables.cpp` |
| 6 | `docs: rewrite if-else note` | `01-Basics/notes/02-if-else.md`, `01-Basics/examples/02-if-else.cpp` |
| 7 | `docs: rewrite loops note` | `01-Basics/notes/03-loops.md`, `01-Basics/examples/03-loops.cpp` |
| 8 | `docs: rewrite arrays note` | `01-Basics/notes/04-arrays.md`, `01-Basics/examples/04-arrays.cpp` |
| 9 | `docs: rewrite functions note` | `01-Basics/notes/05-functions.md`, `01-Basics/examples/05-functions.cpp` |
| 10 | `docs: rewrite input-output note` | `01-Basics/notes/06-input-output.md`, `01-Basics/examples/06-input-output.cpp` |
| 11 | `docs: rewrite strings note` | `01-Basics/notes/07-strings.md`, `01-Basics/examples/07-strings.cpp` |
| 12 | `docs: rewrite pointers note` | `01-Basics/notes/08-pointers.md`, `01-Basics/examples/08-pointers.cpp` |
| 13 | `docs: rewrite references note` | `01-Basics/notes/09-references.md`, `01-Basics/examples/09-references.cpp` |
| 14 | `docs: rewrite type-casting note` | `01-Basics/notes/10-type-casting.md`, `01-Basics/examples/10-type-casting.cpp` |
| 15 | `docs: rewrite enums-structs note` | `01-Basics/notes/11-enums-structs.md`, `01-Basics/examples/11-enums-structs.cpp` |
| 16 | `feat: add auto, scope and lifetime note` | `01-Basics/notes/12-auto-scope-lifetime.md`, `01-Basics/examples/12-auto-scope-lifetime.cpp` |
| 17 | `feat: add file I/O note` | `01-Basics/notes/13-file-io.md`, `01-Basics/examples/13-file-io.cpp` |

### 2. Basics - tasks, problems, exam, projects

| # | Message | Files |
| - | ------- | ----- |
| 18 | `docs: rewrite Basics tasks` | `01-Basics/tasks/task1.md` - `01-Basics/tasks/task13-file-io.md` (13 files) |
| 19 | `docs: rewrite Basics problems` | `01-Basics/problems/easy.md`, `01-Basics/problems/medium.md` |
| 20 | `docs: rewrite Basics exam with separate solutions` | `01-Basics/exam.md`, `01-Basics/exam-solutions.md` |
| 21 | `feat: rewrite calculator project in C++20` | `01-Basics/projects/calculator/main.cpp`, `01-Basics/projects/calculator/README.md` |
| 22 | `feat: rewrite guessing-game project in C++20` | `01-Basics/projects/guessing-game/main.cpp`, `01-Basics/projects/guessing-game/README.md` |
| 23 | `feat: rewrite login-system project in C++20` | `01-Basics/projects/login-system/main.cpp`, `01-Basics/projects/login-system/README.md` |
| 24 | `feat: rewrite binary-to-decimal project in C++20` | `01-Basics/projects/binary-to-decimal/main.cpp`, `01-Basics/projects/binary-to-decimal/README.md` |
| 25 | `docs: rewrite Basics section README` | `01-Basics/README.md` |

### 3. OOP - notes (one commit per note)

| # | Message | Files |
| - | ------- | ----- |
| 26 | `docs: rewrite classes note` | `02-OOP/notes/01-classes.md`, `02-OOP/examples/classes.cpp` |
| 27 | `docs: rewrite encapsulation note` | `02-OOP/notes/02-encapsulation.md`, `02-OOP/examples/encapsulation.cpp` |
| 28 | `docs: rewrite inheritance note` | `02-OOP/notes/03-inheritance.md`, `02-OOP/examples/inheritance.cpp` |
| 29 | `docs: rewrite polymorphism note` | `02-OOP/notes/04-polymorphism.md`, `02-OOP/examples/polymorphism.cpp` |
| 30 | `docs: rewrite abstraction note` | `02-OOP/notes/05-abstraction.md`, `02-OOP/examples/abstraction.cpp` |
| 31 | `docs: rewrite constructors note` | `02-OOP/notes/06-constructors.md`, `02-OOP/examples/constructors.cpp` |
| 32 | `docs: rewrite destructors note` | `02-OOP/notes/07-destructors.md`, `02-OOP/examples/destructors.cpp` |
| 33 | `docs: rewrite static members note` | `02-OOP/notes/08-static.md`, `02-OOP/examples/static.cpp` |
| 34 | `docs: rewrite operator-overloading note` | `02-OOP/notes/09-operator-overloading.md`, `02-OOP/examples/operator-overloading.cpp` |
| 35 | `feat: add smart pointers and RAII note` | `02-OOP/notes/10-smart-pointers-raii.md`, `02-OOP/examples/smart-pointers-raii.cpp` |
| 36 | `feat: add move semantics and rule of 3-5-0 note` | `02-OOP/notes/11-move-semantics.md`, `02-OOP/examples/move-semantics.cpp` |
| 37 | `feat: add templates basics note` | `02-OOP/notes/12-templates-basics.md`, `02-OOP/examples/templates-basics.cpp` |

### 4. OOP - tasks, problems, exam, projects

| # | Message | Files |
| - | ------- | ----- |
| 38 | `docs: rewrite OOP tasks` | `02-OOP/tasks/task1-classes.md` - `02-OOP/tasks/task12-templates.md` (12 files) |
| 39 | `docs: rewrite OOP problems` | `02-OOP/problems/easy.md`, `02-OOP/problems/medium.md` |
| 40 | `docs: rewrite OOP exam with separate solutions` | `02-OOP/exam.md`, `02-OOP/exam-solutions.md` |
| 41 | `feat: rewrite student-system project in C++20` | `02-OOP/projects/student-system/Student.h`, `Student.cpp`, `main.cpp`, `README.md` |
| 42 | `feat: rewrite bank-system project in C++20` | `02-OOP/projects/bank-system/BankAccount.h`, `BankAccount.cpp`, `main.cpp`, `README.md` |
| 43 | `docs: rewrite OOP section README` | `02-OOP/README.md` |

### 5. Data Structures - notes (one commit per note)

| # | Message | Files |
| - | ------- | ----- |
| 44 | `docs: rewrite arrays note` | `03-Data-Structures/notes/01-arrays.md` |
| 45 | `docs: rewrite linked-list note` | `03-Data-Structures/notes/02-linked-list.md` |
| 46 | `docs: rewrite stack note` | `03-Data-Structures/notes/03-stack.md` |
| 47 | `docs: rewrite queue note` | `03-Data-Structures/notes/04-queue.md` |
| 48 | `docs: rewrite deque note` | `03-Data-Structures/notes/05-deque.md` |
| 49 | `feat: add STL containers note` | `03-Data-Structures/notes/06-stl-containers.md` |
| 50 | `feat: add trees and BST note` | `03-Data-Structures/notes/07-trees.md` |
| 51 | `feat: add hash tables note` | `03-Data-Structures/notes/08-hash-tables.md` |
| 52 | `feat: add complexity in practice note` | `03-Data-Structures/notes/09-complexity-in-practice.md` |

### 6. Data Structures - tasks, problems, exam, projects

| # | Message | Files |
| - | ------- | ----- |
| 53 | `docs: rewrite Data Structures tasks` | `03-Data-Structures/tasks/task1.md` - `03-Data-Structures/tasks/task8-hash-tables.md` (8 files) |
| 54 | `docs: rewrite Data Structures problems` | `03-Data-Structures/problems/easy.md`, `medium.md`, `hard.md` |
| 55 | `docs: rewrite Data Structures exam with separate solutions` | `03-Data-Structures/exam.md`, `03-Data-Structures/exam-solutions.md` |
| 56 | `feat: rewrite array-toolkit project in C++20` | `03-Data-Structures/projects/array-toolkit/main.cpp`, `README.md` |
| 57 | `feat: rewrite linked-list-manager project in C++20` | `03-Data-Structures/projects/linked-list-manager/main.cpp`, `README.md` |
| 58 | `feat: rewrite stack-simulator project in C++20` | `03-Data-Structures/projects/stack-simulator/main.cpp`, `README.md` |
| 59 | `feat: rewrite queue-system project in C++20` | `03-Data-Structures/projects/queue-system/main.cpp`, `README.md` |
| 60 | `docs: rewrite Data Structures section README` | `03-Data-Structures/README.md` |

### 7. Close

| # | Message | Files |
| - | ------- | ----- |
| 61 | `docs: add this commit plan` | `COMMIT_PLAN.md` |

## What changed on purpose, and what did not

- **Changed:** every note rewritten in a human voice, C++17 raised to C++20, `using namespace std;` removed everywhere, exams rebuilt with separate solutions, 9 new notes added, 19 visual assets added, projects rewritten and split where it helps (OOP projects now have headers).
- **Kept:** the 3-level structure, the notes/tasks/projects/problems/exam rhythm, the original project names and folder layout, except one fix: the old folder `bank system` (with a space) becomes `bank-system`.
- **Not done:** no GitHub Actions, no CI, no new sections beyond the 9 new notes. A future `04-Algorithms` section is mentioned as planned in the Data Structures README and exam, with no link, because it does not exist yet. The next repo, for C#, is a separate job and starts only after Mohamed approves this one.
