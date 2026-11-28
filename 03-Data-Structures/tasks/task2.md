# Task 2 - Linked List Manager

## Goal

Build a singly linked list from scratch, with insert, delete, search and reverse. This is the task where drawing boxes and arrows on paper saves you an hour of debugging.

## Steps

1. Define a `Node` with an int value and a `next` pointer.
2. Implement insert at the head, insert at the tail, and insert after a given value.
3. Implement delete by value. Handle the case where the value is at the head.
4. Implement search, returning true or false.
5. Implement reverse in place, using the three-pointer trick from the notes.
6. Print the list after every operation so you can see the rewiring.

## Check yourself

- Inserting into an empty list works.
- Deleting a value that is not there does not crash.
- Reversing a list twice gives you back the original order.
- Every node you create with `new` is deleted before the program ends.

Related note: [02 - Linked Lists](../notes/02-linked-list.md). Related project: [linked-list-manager](../projects/linked-list-manager/).
