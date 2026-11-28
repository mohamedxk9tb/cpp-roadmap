# Task 5 - Deque Playground

## Goal

Get comfortable using both ends of a deque. Push and pop from the front and the back until it stops feeling confusing.

## Steps

1. Use `std::deque<int>` and try push_front, push_back, pop_front and pop_back, printing the contents after each step.
2. Write a palindrome checker with a deque. Pop from both ends and compare until one character is left or you find a mismatch.
3. Build the hand-rolled circular deque from the notes and run the same tests on it.
4. Solve a sliding window problem with a window of 3 on a small array, using a deque to track the maximum.

## Check yourself

- "racecar" is a palindrome, "hello" is not, and a single character is a palindrome.
- The hand-rolled deque and `std::deque` agree on every test.
- The sliding window output matches a hand calculation on paper.
- You can say, without looking, which end each operation touches.

Related note: [05 - Deque](../notes/05-deque.md).
