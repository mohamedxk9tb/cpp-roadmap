# Calculator

A menu calculator that keeps running until you quit. It practices variables, input and output, `if` and `switch`, loops, and functions, all in one small program.

## How to build and run

```bash
g++ -std=c++20 -Wall -Wextra -o /tmp/calculator main.cpp
/tmp/calculator
```

## How it works

The program shows a menu in a `do-while` style loop, reads your choice, then reads two numbers. A `switch` picks the operation. Division checks for zero before it divides, because dividing by zero is the one input that would break the maths. Bad input, like typing a letter where a number belongs, clears the error and asks again instead of crashing or looping forever.

## Sample run

```text
--- Calculator ---
1. Add
2. Subtract
3. Multiply
4. Divide
5. Quit
Choose an option: 1
Enter first number: 10
Enter second number: 5
Result: 15
```

## What it practices

- Notes 01, 02, 03, 05, 06: variables, decisions, loops, functions, input/output
- Input validation with `std::cin` checks
- Splitting work into `printMenu` and `readNumber` instead of one giant `main`

## Try it yourself

- Add a power operation and a remainder operation.
- Add a running history that prints the last three results before the menu.
- Limit the user to three bad inputs in a row, then quit with a message.
