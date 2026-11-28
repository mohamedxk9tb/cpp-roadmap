# Stack Simulator

A stack built by hand in C++20, plus the three jobs a stack is actually good at: undo order, bracket checking, and reversing text. No `std::stack` inside. The stack here is a dynamic array that grows by doubling, with explicit overflow and underflow handling.

## What it does

- Push, pop, top, isEmpty and size on a hand-rolled dynamic array
- Bracket checker for `()`, `[]` and `{}`
- String reverser using the stack
- A short undo demo showing LIFO order

## How to run

```bash
g++ -std=c++20 -Wall -Wextra -o /tmp/stack-simulator main.cpp
/tmp/stack-simulator
```

## Expected output

```text
Top is 30
Popped 30
Popped 20
Top is now 10
Size: 1
Undo demo: pushed write, save, send. Undo pops send first.
({[]}) : balanced
([)]   : not balanced
((()   : not balanced
empty  : balanced
Reverse of 'hello' is 'olleh'
```

## How it works

The stack stores values in a dynamic array and tracks the top with an index starting at -1. Push moves the index up and stores. Pop returns the top and moves the index down. Both check their edge case first: push grows the array when full, pop reports underflow when empty instead of crashing.

The bracket checker pushes every opening bracket. On a closing bracket it pops and checks the pair matches. If the stack is empty when a closing bracket arrives, or anything is left at the end, the input is not balanced. That is LIFO doing real work: the most recent opening bracket must close first.

The reverser pushes every character, then pops them all out. The order flips, because the last character pushed is the first one popped.

## Try it yourself

- Push 100 values and check the growth still works.
- Pop from an empty stack and check it reports underflow.
- Feed the bracket checker `({)}` and explain, out loud, why it fails.
