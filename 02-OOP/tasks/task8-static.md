# Task 8 - Static Members

Related note: [08 - Static Members](../notes/08-static.md)

## Goal

Keep one count for the whole class, not one per object. Build a class that knows how many of it exist right now.

## Steps

1. Write a `Player` class with a private name and a private static `totalPlayers`.
2. Define the static member outside the class and set it to 0.
3. Make the constructor add 1 and the destructor subtract 1.
4. Add a static `getTotal()` function.
5. In `main`, print the total before any player exists, create two players, print it again, create one more inside a block, print it inside the block, and print it after the block ends.

## Check yourself

- The total is 0, then 2, then 3 inside the block, then 2 after it.
- `Player::getTotal()` works before any object exists.
- The outside definition of `totalPlayers` is present. Try deleting it once, read the linker error, then put it back.
- You can explain why a static function cannot read the name of a player.
