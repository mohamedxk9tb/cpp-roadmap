# Medium Problems - 01 Basics

Six problems that need a bit more thought. Each one combines two or three notes. Hints are included, full solutions are not.

## 1. Palindrome Checker

Read a word and print whether it reads the same forwards and backwards, like "level" or "madam". Ignore case, so "Level" still counts.

Hint: build the reversed word first, then compare the two strings with `==`. For case, convert each character to lowercase as you go. Think about where that conversion belongs.

## 2. Prime Number Checker

Read an integer `n` and print whether it is prime. A prime has exactly two divisors: 1 and itself.

Hint: loop from 2 up to `n - 1` and check `n % i == 0`. If you find a divisor, it is not prime and you can `break` early. What should you print for 0, 1, and 2? Handle those first.

## 3. Gradebook Average

Read 5 marks into an array, then print the average, the highest mark, and the lowest mark, each with a label.

Hint: one loop can find the total, the highest, and the lowest all at once if you update all three inside it. Initialise highest to the first element, not to 0, or a class of negative marks would break it. Cast for the average.

## 4. Simple Menu Calculator

Show a menu in a loop: 1. Add, 2. Subtract, 3. Multiply, 4. Divide, 5. Quit. Keep showing the menu until the user picks 5. For division, refuse to divide by zero.

Hint: a `do-while` loop fits the menu shape, because you want to show it at least once. Use a `switch` for the choice, and read the two numbers inside each case or before the switch. Decide which reads cleaner.

## 5. Count Vowels in a Sentence

Read a full sentence with `std::getline` and count how many vowels it has (a, e, i, o, u, in either case). Print the count and the sentence length.

Hint: loop over every character, convert it to lowercase for the check, and test it against the five vowels. A small helper function like `isVowel(char c)` keeps the loop readable.

## 6. Binary to Decimal, by Hand

Read a binary string like `1011` from the user and print its decimal value, 11. Do not use a library function that does the conversion for you. Walk the string yourself.

Hint: start with `result = 0`. For each character from left to right, do `result = result * 2 + (c - '0')`. Trace it on paper with `1011` first, then code it. What should happen if the user types a character that is not 0 or 1?

---

[Back to Basics](../README.md) | [Easy problems](easy.md) | [Exam](../exam.md)
