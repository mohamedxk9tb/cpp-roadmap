# Medium Problems - Data Structures

These ask you to think about the structure, not just the code. Draw the picture first if you get stuck.

## 1. Remove duplicates from a sorted array

You have a sorted array with repeated values. Remove the duplicates in place and return the new length. Example: `[1, 1, 2, 2, 3]` becomes `[1, 2, 3]` with length 3.

Hint: Use two pointers. One walks through the array, the other tracks where the next unique value should go. Because the array is sorted, duplicates always sit next to each other.

## 2. Middle of a linked list

Find the middle node of a singly linked list in one pass, without counting the nodes first.

Hint: Two pointers. One moves one step at a time, the other moves two steps. When the fast one reaches the end, the slow one is in the middle. Ask yourself what happens with an even number of nodes.

## 3. Valid parentheses

Given a string of brackets `()[]{}`, decide if it is balanced. `()[]{}` is balanced, `([)]` is not.

Hint: This is the stack exercise from the notes. Push opening brackets, pop and check on closing ones. What should happen if you meet a closing bracket while the stack is empty?

## 4. First non-repeating character

Given a string, find the first character that appears exactly once. Example: `"swiss"` gives `'w'`.

Hint: Count frequencies first with an unordered_map, then walk the string again in order and return the first character whose count is 1. Why two passes instead of one?

## 5. Kth smallest in a BST

Given a binary search tree, find the kth smallest value.

Hint: In-order traversal visits values in sorted order. Count as you go, and stop when you hit k. You do not need to visit the whole tree if k is small.

## 6. Implement a queue using two stacks

Build a queue where enqueue and dequeue are implemented with two stacks. Enqueue should be cheap, dequeue may move elements between the stacks.

Hint: Push new items onto stack A. To dequeue, if stack B is empty, pop everything from A onto B, which reverses the order, then pop from B. Think about why that reversal gives you FIFO from LIFO parts.
