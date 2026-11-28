# Linked List Manager

A singly linked list built by hand in C++20, node by node, pointer by pointer. No `std::list` inside. If you want to understand why pointers feel scary, this is the project that makes them feel normal.

## What it does

- Insert at the head, at the tail, and after a given value
- Delete by value, including the head case
- Search, size, and print
- Reverse in place with O(1) extra space
- Frees every node in the destructor, so no leaks

## How to run

```bash
g++ -std=c++20 -Wall -Wextra -o /tmp/linked-list-manager main.cpp
/tmp/linked-list-manager
```

## Expected output

```text
After tail inserts: 10 -> 20 -> 30 -> nullptr
After insert head 5: 5 -> 10 -> 20 -> 30 -> nullptr
After insert 25 after 20: 5 -> 10 -> 20 -> 25 -> 30 -> nullptr
Search 25: found
Search 99: not found
Size: 5
After removing 20: 5 -> 10 -> 25 -> 30 -> nullptr
After reverse: 30 -> 25 -> 10 -> 5 -> nullptr
```

## How it works

Each node holds a value and a pointer to the next node. The list only remembers the head. Inserting after a node rewires two pointers: the new node points at the old next node first, then the current node points at the new node. That order matters. Do it backwards and you lose the rest of the list.

Delete is the same idea in reverse. Find the node before the one you want to remove, point it at the victim's next node, then delete the victim. The head case is special because there is no node before it, so it gets its own branch.

Reverse uses three pointers: previous, current, and next. At each step you save the next node, flip the current arrow backwards, then walk all three forward. Draw it on paper once and it will stick.

## Try it yourself

- Delete a value that is not in the list and check it does not crash.
- Reverse an empty list and a one-node list.
- Insert after the last node and confirm the tail still ends in `nullptr`.
