# Task 7 - Destructors

Related note: [07 - Destructors](../notes/07-destructors.md)

## Goal

Watch objects clean up after themselves. Print the order things are destroyed in, and see what happens when cleanup is skipped.

## Steps

1. Write a `Session` class whose constructor prints `Session started.` and whose destructor prints `Session ended.`
2. Create a session inside a function, call the function from `main`, and print a line before and after the call.
3. Add a second session inside the same function and write down the order the destructors run in.
4. Create a session with `new`, do not call `delete`, and run the program. Note which message is missing. Then add the `delete` and run it again.

## Check yourself

- The destructor messages appear in reverse order of construction.
- The version without `delete` is missing the `Session ended.` line, and you can explain why.
- You never called the destructor directly.
- You can explain why a base class destructor should be virtual.
