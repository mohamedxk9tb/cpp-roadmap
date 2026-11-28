# Easy Problems - 01 Basics

Six warm-up problems. Solve them in order if you can, but any order works. Hints are included. Full solutions are not, on purpose. If you get stuck for more than 20 minutes on one problem, reread its note, then ask a classmate.

## 1. Hello, Your Name

Ask the user for their name and age, then print: `Hello <name>, you are <age> years old.`

Hint: use `std::string` and `std::getline` if the name might have a space. Print a prompt before you read anything, or the user will not know the program is waiting.

## 2. Sum of Two Numbers

Read two integers and print their sum, difference, product, and quotient.

Hint: watch out for integer division. If you want a decimal quotient, cast one side to `double` before you divide. Print the quotient with two decimal places.

## 3. Even or Odd

Read an integer and print whether it is even or odd.

Hint: the remainder operator `%` is your friend. What does `n % 2` give you for an even number? Test with 0 and with a negative number too.

## 4. Largest of Three

Read three integers and print the largest one.

Hint: start by assuming the first number is the largest, then compare the other two against it one at a time. An `if` without an `else` works fine here.

## 5. Print Numbers 1 to N

Read `n` from the user and print the numbers from 1 to `n`, one per line, then print their sum.

Hint: a `for` loop with a counter and a running total variable that starts at 0. Add the counter to the total inside the loop.

## 6. Reverse a String

Read a word from the user and print it reversed.

Hint: loop from `word.length() - 1` down to 0, printing one character at a time. Remember that the last index is length minus one, not length.

---

[Back to Basics](../README.md) | [Medium problems](medium.md) | [Exam](../exam.md)
