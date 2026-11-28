# Task 2 - Encapsulation

Related note: [02 - Encapsulation](../notes/02-encapsulation.md)

## Goal

Turn the loose `Car` from Task 1 into a guarded class. No outside code should be able to set a negative price or a year in the future.

## Steps

1. Make `brand`, `year`, and `price` private.
2. Add a constructor that takes all three and fixes bad values: a negative price becomes 0, a year after 2026 becomes 2026.
3. Add getters for all three fields and a setter for `price` that refuses negative values and returns `false` when it refuses.
4. In `main`, try to set a negative price through the setter and print the result. Try to write `car.price = -5;` directly and read the compiler error, then delete that line.

## Check yourself

- The direct assignment line fails to compile, and you understand why that failure is the point.
- The setter returns `false` for a negative price and the price stays unchanged.
- All getters are marked `const`.
- The code compiles clean with `g++ -std=c++20 -Wall -Wextra`.
