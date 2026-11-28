# Task 10 - Smart Pointers

Related note: [10 - Smart Pointers and RAII](../notes/10-smart-pointers-raii.md)

## Goal

Replace manual memory management with smart pointers, and see the cleanup happen on its own.

## Steps

1. Write a small class `Note` with a title, a constructor that prints `Created: <title>`, and a destructor that prints `Destroyed: <title>`.
2. Create one with `std::make_unique<Note>` inside a function, and watch the destroy message appear when the function returns, with no `delete` anywhere.
3. Create one with `std::make_shared<Note>`, copy the shared pointer, print `use_count()` before and after the copy goes out of scope.
4. Create a `std::weak_ptr<Note>` to the shared note, call `lock()` while it lives, then check `expired()` after the owner dies.
5. Try to copy a `unique_ptr` and read the error. Then move it with `std::move` and confirm it works.

## Check yourself

- There is no `new` or `delete` in your file.
- The destroy messages appear exactly when the owners die.
- `use_count()` goes up with the copy and down when the copy dies.
- The weak pointer reports the object as expired after the owner dies.
- You can say which smart pointer you would reach for first, and why.
