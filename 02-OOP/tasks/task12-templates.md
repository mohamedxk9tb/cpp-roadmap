# Task 12 - Templates

Related note: [12 - Templates Basics](../notes/12-templates-basics.md)

## Goal

Write one function that works for many types, and one small generic class.

## Steps

1. Write a function template `maxOf` that returns the larger of two values, as in note 12. Test it with `int`, `double`, and `std::string`.
2. Write a function template `swapValues` that swaps two values of any type, and test it with two ints and two strings.
3. Write a class template `Box<T>` that holds one value, with `set`, `get`, and a constructor. Test it with an `int` box and a `std::string` box.
4. Try calling `maxOf(3, 2.5)` with mixed types and read the error. Fix it by making both arguments the same type.
5. Move the `Box` template into a header file and include it from `main.cpp`. Confirm it still compiles.

## Check yourself

- One definition of `maxOf` serves all three types.
- The template code lives in a header, not a .cpp file, and you know why.
- The mixed-type call fails, and you can explain why `T` cannot be two types at once.
- You can explain when a template is worth it and when a plain function is simpler.
