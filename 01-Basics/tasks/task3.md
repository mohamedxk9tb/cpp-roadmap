# Task 3 - Guessing Loop

Related note: [03 - Loops](../notes/03-loops.md)

## Goal

Pick a secret number in your code, give the user 5 tries to guess it, and tell them higher or lower after each guess.

## Steps

1. Create `task3.cpp` with a secret number, for example 42.
2. Use a `for` loop for 5 tries.
3. Read a guess each round. If it matches, print a win message and `break` out.
4. If it is too low, print "Higher". If it is too high, print "Lower".
5. If the loop ends with no correct guess, print the secret number.

## Check yourself

- Does the program stop early on a correct guess?
- Does it really give only 5 tries, not 4 or 6?
- What happens if the user guesses correctly on the last try?
- Could you change the secret number in one place only?
