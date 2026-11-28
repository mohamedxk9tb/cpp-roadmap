# Guessing Game

The computer picks a secret number from 1 to 100. You get 7 tries. After each guess it tells you higher or lower.

## How to build and run

```bash
g++ -std=c++20 -Wall -Wextra -o /tmp/guessing-game main.cpp
/tmp/guessing-game
```

## How it works

The secret number comes from `<random>`, not from the old `rand()` function. `std::random_device` seeds a Mersenne Twister generator, and `std::uniform_int_distribution<int>(1, 100)` gives a fair number in range. That is the modern way, and it avoids the repeating sequences beginners get when they forget to seed `rand()`.

A `for` loop counts the 7 tries. Each guess is checked for valid input, for range, and then compared with the secret. A correct guess returns from `main` early. If the loop ends, the program reveals the number.

## Sample run

```text
I picked a number from 1 to 100.
You have 7 tries. Good luck!
Try 1/7. Your guess: 50
Lower.
Try 2/7. Your guess: 25
Higher.
Try 3/7. Your guess: 37
Correct! You got it in 3 tries.
```

## What it practices

- Notes 02, 03, 06: decisions, loops, input validation
- `const` for the secret number and the try limit
- Modern random numbers with `<random>`

## Try it yourself

- Let the player pick easy (1-50, 10 tries) or hard (1-500, 8 tries) at the start.
- Track the best score in a file, so the fewest tries wins across runs.
- After a win, ask if the player wants to play again.
