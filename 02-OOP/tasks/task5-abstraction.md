# Task 5 - Abstraction

Related note: [05 - Abstraction](../notes/05-abstraction.md)

## Goal

Design a contract first, then fill it in. Write an abstract `PaymentMethod` and two ways to pay.

## Steps

1. Write an abstract class `PaymentMethod` with a pure virtual `pay(double amount)` function and a virtual destructor.
2. Write a `Cash` class that prints `Paid $X in cash.` and a `Card` class that prints `Charged $X to card.` for the amount given.
3. Try to create a `PaymentMethod` object directly. Read the error, then delete that line.
4. In `main`, store a cash payment and a card payment in a `std::vector<std::unique_ptr<PaymentMethod>>` and call `pay(50.0)` on each.
5. Add a third payment method of your own, for example `Wallet`, without touching the loop.

## Check yourself

- The direct creation of `PaymentMethod` fails to compile, and you know why.
- Both payments print their own message through the same loop.
- Adding the third method needed no change to the loop.
- You can explain when an abstract class is the right choice and when a plain virtual function is enough.
