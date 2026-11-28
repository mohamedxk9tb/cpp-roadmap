# Easy Problems - Data Structures

Warm up. Get the syntax right, get the idea right, then move on. Each problem has a hint. Try it without the hint first.

## 1. Find the maximum

Read 10 integers into an array and print the largest one.

Hint: Start with the first element as your current max, then compare each new element against it. Do not start with 0, because all the numbers might be negative.

## 2. Reverse an array

Reverse an array in place, without creating a second array.

Hint: Swap the first element with the last, the second with the second-last, and keep going until the two pointers meet in the middle.

## 3. Count even numbers

Given a list of integers, count how many are even.

Hint: A number is even if `value % 2 == 0`. Walk the list once and keep a counter.

## 4. Search in a linked list

Write a function that takes the head of a linked list and a value, and returns true if the value is in the list.

Hint: Walk from head to `nullptr`. At each node, compare. If you reach the end without a match, the answer is false.

## 5. Stack push and pop

Implement a stack with push, pop and top, then push 5, 10, 15 and pop them all, printing each popped value.

Hint: Popping should print 15, then 10, then 5. If your output is 5, 10, 15, you built a queue by accident.

## 6. Queue in order

Enqueue the names Ahmed, Sara, Omar, Lina, then dequeue them all and print each one as it leaves.

Hint: The output order should be exactly the input order. That is the whole point of a queue.
