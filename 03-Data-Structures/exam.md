# Exam - 03 Data Structures

Closed book. No peeking at the notes until you finish. Time: 90 minutes. Total: 100 marks.

## Part A - Multiple Choice (10 questions, 3 marks each = 30)

Choose one answer per question.

**1.** Accessing `arr[500]` in an array of 1000 ints is:
- a) O(n)
- b) O(1)
- c) O(log n)
- d) O(n log n)

**2.** Which operation is O(1) for a singly linked list if you already hold a pointer to the node?
- a) Finding the 100th node
- b) Inserting a node right after that node
- c) Searching for a value
- d) Finding the last node

**3.** A stack is best described as:
- a) First in, first out
- b) Last in, first out
- c) Sorted order
- d) Random access

**4.** Which structure serves requests in the order they arrived?
- a) Stack
- b) Queue
- c) Binary search tree
- d) Hash table

**5.** A deque supports:
- a) Push and pop at the back only
- b) Push and pop at the front only
- c) Push and pop at both ends
- d) Access by key only

**6.** You need fast lookup by key, and you do not care about order. Best pick?
- a) `std::map`
- b) `std::vector`
- c) `std::unordered_map`
- d) `std::set`

**7.** In-order traversal of a binary search tree prints the values in:
- a) Random order
- b) Reverse sorted order
- c) Sorted order
- d) Insertion order

**8.** Two different keys land in the same hash bucket. This is called:
- a) A rehash
- b) A collision
- c) A load factor
- d) An overflow

**9.** Load factor is defined as:
- a) Buckets divided by entries
- b) Entries divided by buckets
- c) Collisions divided by buckets
- d) Hash value divided by table size

**10.** Inserting 1, 2, 3, 4, 5 in order into a plain BST (no balancing) gives search time of:
- a) O(1)
- b) O(log n)
- c) O(n)
- d) O(n log n)

## Part B - Short Answer (5 questions, 6 marks each = 30)

**1.** Explain, in your own words, why inserting in the middle of an array is O(n) while inserting after a known node in a linked list is O(1). Give a real-life example for each. (6)

**2.** A text editor has undo and redo. Which structure fits undo, and why? What goes wrong if you use a queue for undo instead? (6)

**3.** Compare `std::map` and `std::unordered_map`. When would you pick each one? Give one concrete use case for each. (6)

**4.** A hash table has 10 buckets and 8 entries. What is its load factor? What happens as the load factor keeps rising, and how does rehashing fix it? (6)

**5.** You have a million records and you search by ID all day. A friend suggests a linked list "because inserts are fast". Is that good advice? Explain your answer with Big-O, and say what you would use instead. (6)

## Part C - Coding (3 tasks, 40 marks total)

**Task 1 - Implement a stack from scratch (12 marks)**
Write a C++ class `Stack` using a dynamic array or a linked list, not `std::stack`. It must support `push`, `pop`, `top`, `isEmpty`, and `size`. Handle overflow and underflow without crashing. Show a small `main` that pushes 1, 2, 3 and pops them all, printing each popped value.

**Task 2 - Reverse a linked list (13 marks)**
Write a function that reverses a singly linked list in place, using O(1) extra space. Include the `Node` definition, the reverse function, and a `main` that builds 1 -> 2 -> 3 -> 4, reverses it, and prints 4 -> 3 -> 2 -> 1. Free the memory at the end.

**Task 3 - Bracket checker (15 marks)**
Write a program that reads a string and checks whether its brackets `()`, `[]`, `{}` are balanced, using a stack you implement or `std::stack`. It must handle `({[]})` as balanced, `([)]` as not balanced, and an empty string as balanced. Explain in a short comment why a stack is the right structure for this job.

## Marking scheme (out of 100)

| Part | Marks |
|------|-------|
| Part A - MCQs (10 x 3) | 30 |
| Part B - Short answer (5 x 6) | 30 |
| Part C - Task 1 stack | 12 |
| Part C - Task 2 reverse list | 13 |
| Part C - Task 3 bracket checker | 15 |
| **Total** | **100** |

Pass mark: 60. If you score under 60, redo the notes for the parts you missed and sit the exam again. If you score over 85, move on to the problems in `problems/hard.md` and try to break your own solutions.

## Prev / Next

- Prev: [02 - OOP exam](../02-OOP/exam.md)
- Next: 04 - Algorithms exam (planned - not in this repo yet)
