# 02-OOP - Easy Problems

Six problems to warm up. Each one maps to a note. Write the code, compile it with `g++ -std=c++20 -Wall -Wextra`, and run it.

## 1. A rectangle class

Write a `Rectangle` class with private `width` and `height`, a constructor, getters, and functions `area()` and `perimeter()`. Reject negative values in the constructor by setting them to 0.

Hint: this is encapsulation plus constructors. Start from note 02, then check note 06 for the initializer list.

## 2. A counter that counts itself

Write a `Ticket` class with a static counter that goes up every time a ticket is created and down every time one is destroyed. Add a static `getTotal()` function. Create three tickets inside a block, print the total inside and outside the block.

Hint: remember the outside definition of the static member, or the linker will complain. See note 08.

## 3. Animals that speak

Write a base class `Animal` with a virtual `speak()` function. Write `Dog`, `Cat`, and `Cow` classes that override it. Store them in a `std::vector<std::unique_ptr<Animal>>` and call `speak()` on each in a loop.

Hint: the base needs a virtual destructor. If `speak` is not virtual, every animal will say the same thing. See note 04.

## 4. A safe bank account

Write a `BankAccount` class like the one in note 02, but add a `transferTo(BankAccount& other, double amount)` function. It should withdraw from one account and deposit into the other, and return `false` if the amount is invalid or too large. Nothing should change if the transfer fails.

Hint: reuse `withdraw` and `deposit` inside `transferTo`. Do not touch the other account's private balance directly.

## 5. Points that add up

Write a `Point` class with `x` and `y`. Overload `operator+` so two points add coordinate by coordinate, and overload `operator<<` so a point prints as `(x, y)`.

Hint: `operator<<` must be a friend function, because the left side is the stream. See note 09.

## 6. A unique gift

Write a function that creates a `std::unique_ptr<std::string>` holding a message, returns it, and prints the message in `main`. Then try to copy the pointer in `main` and read the error. Fix it by moving the pointer instead.

Hint: `std::make_unique` is your friend. A `unique_ptr` cannot be copied, only moved. See note 10.
