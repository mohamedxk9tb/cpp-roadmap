# Binary to Decimal

Converts both ways: binary to decimal, and decimal to binary. No library conversion function does the work. The code walks the digits itself, which is the whole point.

## How to build and run

```bash
g++ -std=c++20 -Wall -Wextra -o /tmp/binary-to-decimal main.cpp
/tmp/binary-to-decimal
```

## How it works

Binary to decimal uses the doubling trick. Start at 0, read each digit from left to right, and do `result = result * 2 + digit`. For `1011`, that goes 0, 1, 2, 5, 11. The `c - '0'` step turns the character `'1'` into the number 1, using the fact that digit characters sit next to each other in the character table.

Decimal to binary goes the other way. Keep taking the remainder when you divide by 2, prepend it to the answer, and divide by 2 until nothing is left. Input is checked first: binary input must contain only 0 and 1, and it must fit in 62 digits so the result fits in a `long long`. Decimal input must not be negative.

## Sample run

```text
1. Binary to decimal
2. Decimal to binary
Choose an option: 1
Enter a binary number: 1011
1011 in decimal is 11
```

## What it practices

- Notes 03, 07, 10: loops, strings, type casting
- Validating a string character by character
- `char` to `int` conversion with `c - '0'`

## Try it yourself

- Add hexadecimal to decimal as a third option.
- Print the working steps, one line per digit, so a learner can follow the doubling.
- Accept binary numbers with spaces, like `1011 0010`, and ignore the spaces.
