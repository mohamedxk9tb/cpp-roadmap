# Task 11 - Move Semantics

Related note: [11 - Move Semantics](../notes/11-move-semantics.md)

## Goal

Feel the difference between copying and moving. Build a class that holds a vector, copy it once, move it once, and compare the output.

## Steps

1. Write a class `Bag` that holds a `std::vector<int>`. Give it a constructor that fills the vector, a copy constructor, and a move constructor, each printing which one ran.
2. In `main`, create a bag, copy it, and check the output says copied.
3. Move the original into a new bag with `std::move`, print both sizes, and note that the source is now empty.
4. Add a move assignment operator, create a third bag, move-assign into it, and check the output.
5. Mark both move operations `noexcept` and explain, in one sentence, why that matters for `std::vector`.

## Check yourself

- The copy and the move print different messages, so you can tell them apart.
- After the move, the source size is 0 and the target holds the data.
- The moved-from bag is not read for its old values afterwards.
- You can explain the Rule of Three, the Rule of Five, and the Rule of Zero in your own words.
