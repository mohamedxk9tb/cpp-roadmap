# 03 - Data Structures

So you know how to write loops and functions now. Good. The next question is where do you actually put your data while the program runs, and how do you get it back fast when you need it?

That is what this whole section is about. A data structure is just a way of organising stuff in memory so the operations you care about stay cheap. Pick the wrong one and a program that should take a second takes a minute. Pick the right one and the same code feels like magic.

I learned this the hard way. I once stored a whole student list in a plain array and deleted from the middle in a loop. Every delete shifted everything after it. It worked for 50 students. It crawled for 50,000. That afternoon taught me more than any lecture did.

## What you will learn

You will build the classic structures by hand first, then you will meet the versions the standard library gives you for free. Building them yourself matters. When you have written a linked list and chased a dangling pointer at 2am, you never forget why `std::vector` exists.

## Contents

| # | Note | What it covers |
|---|------|----------------|
| 01 | [Arrays](notes/01-arrays.md) | Fixed-size storage, indexing, why it is fast and where it hurts |
| 02 | [Linked Lists](notes/02-linked-list.md) | Nodes, pointers, insert and delete without shifting |
| 03 | [Stacks](notes/03-stack.md) | Last in, first out, undo, brackets, function calls |
| 04 | [Queues](notes/04-queue.md) | First in, first out, printers, waiting lines, BFS |
| 05 | [Deques](notes/05-deque.md) | Double-ended, push and pop from both sides |
| 06 | [STL Containers](notes/06-stl-containers.md) | vector, string, map, set, unordered_map, and how to choose |
| 07 | [Trees](notes/07-trees.md) | Binary trees, BST, traversals, when a tree beats a list |
| 08 | [Hash Tables](notes/08-hash-tables.md) | Hashing, collisions, load factor, what unordered_map really does |
| 09 | [Complexity in Practice](notes/09-complexity-in-practice.md) | Big-O with real timings, measuring, choosing by use case |

## Learning flow

Read them in order the first time. Arrays first, because everything else is a reaction to what arrays cannot do well. Linked lists answer the shifting problem. Stacks and queues are just lists with strict rules about which end you touch. Deques loosen those rules a bit. Then the STL note shows you the ready-made tools, and trees and hash tables show you the two big ideas that make searching fast. Finish with complexity in practice, because that note is where you learn to measure instead of guessing.

Each note ends with practice and a link to a task. Do the task. Reading about a stack is not the same as debugging one.

## Tasks

- [Task 1 - Array toolkit](tasks/task1.md)
- [Task 2 - Linked list manager](tasks/task2.md)
- [Task 3 - Stack simulator](tasks/task3.md)
- [Task 4 - Queue system](tasks/task4.md)
- [Task 5 - Deque playground](tasks/task5.md)
- [Task 6 - STL containers](tasks/task6-stl.md)
- [Task 7 - Trees](tasks/task7-trees.md)
- [Task 8 - Hash tables](tasks/task8-hash-tables.md)

## Problems

- [Easy](problems/easy.md) - warm up, get the syntax right
- [Medium](problems/medium.md) - think about the structure, not just the code
- [Hard](problems/hard.md) - the ones that make you stare at the ceiling for a while

## Projects

Build all four. They live in `projects/` and each one has its own README and a `main.cpp` you can compile yourself.

| Project | What you build |
|---------|---------------|
| [array-toolkit](projects/array-toolkit/) | Search, sort, insert and delete on a hand-rolled dynamic array |
| [linked-list-manager](projects/linked-list-manager/) | A full singly linked list with insert, delete, reverse and search |
| [stack-simulator](projects/stack-simulator/) | A stack with undo, bracket checking and a tiny expression helper |
| [queue-system](projects/queue-system/) | A queue with priorities, waiting times and a simulation loop |

Every project implements its structure by hand. No wrapping `std::vector` and calling it a day. The point is the internals.

## Exam

When you finish the notes, tasks and at least the easy and medium problems, sit the [exam](exam.md). It is marked out of 100. Answers and full code are in [exam-solutions.md](exam-solutions.md), but try it closed-book first. Seriously. Peeking early only cheats you.

## How to compile the projects

```bash
g++ -std=c++20 -Wall -Wextra -o /tmp/array-toolkit projects/array-toolkit/main.cpp
./tmp/array-toolkit
```

Same pattern for the other three. If you get a warning, fix it. Warnings in this section are usually a bug waiting to happen.

## Prev / Next

- Prev: [02 - OOP](../02-OOP/README.md)
- Next: 04 - Algorithms (planned - not in this repo yet)
