# Task 3 - Stack Simulator

## Goal

Build a stack and use it for three real jobs: undo, bracket checking, and reversing text. By the end, LIFO should feel obvious, not just memorised.

## Steps

1. Implement a stack with push, pop, top, isEmpty and size. Use a dynamic array that grows.
2. Add an undo demo. Push actions as strings, then undo them one by one and print each one.
3. Add a bracket checker for `()`, `[]` and `{}`. Test it on `({[]})`, `([)]`, `((()`, and an empty string.
4. Add a string reverser that pushes every character and pops them all out.
5. Try popping from an empty stack and pushing past the first capacity. Make sure neither crashes.

## Check yourself

- Popping 1, 2, 3 in that push order prints 3, 2, 1.
- The bracket checker says balanced only for genuinely balanced input.
- Undo removes the most recent action first, every time.
- The program reports underflow clearly instead of crashing.

Related note: [03 - Stacks](../notes/03-stack.md). Related project: [stack-simulator](../projects/stack-simulator/).
