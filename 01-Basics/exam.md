# Exam - 01 Basics

Total: 100 marks. Time: 90 minutes. No internet, no notes for the multiple choice and short answer parts. For the coding tasks you may use your own notes from this section.

## Marking scheme

| Part | Questions | Marks each | Total |
|------|-----------|------------|-------|
| A - Multiple choice | 10 | 3 | 30 |
| B - Short answer | 5 | 6 | 30 |
| C - Coding tasks | 3 | - | 40 |
| **Total** | | | **100** |

Coding tasks: Task 1 is 10 marks, Task 2 is 14 marks, Task 3 is 16 marks. Partial marks are given for code that compiles and does part of the job, even if the output is not perfect.

## Part A - Multiple choice (30 marks, 3 each)

**1.** What is the first index of an array `int a[5];`?
a) 1
b) 0
c) 5
d) -1

**2.** What does `5 / 2` give in C++ when both are `int`?
a) 2.5
b) 2
c) 3
d) 2.0

**3.** Which operator compares two values for equality?
a) `=`
b) `==`
c) `!=`
d) `:=`

**4.** What does `int* p = nullptr;` mean?
a) `p` points to the integer 0
b) `p` points to nothing yet
c) `p` is an integer with value 0
d) `p` is uninitialised

**5.** Which of these is a reference declaration?
a) `int* r = &x;`
b) `int& r = x;`
c) `int r = x;`
d) `int r = &x;`

**6.** What does `static_cast<double>(7) / 2` give?
a) 3
b) 3.5
c) 4
d) 3.0, as an integer

**7.** In a `for (int i = 0; i < 5; ++i)` loop, how many times does the body run?
a) 4
b) 5
c) 6
d) It runs forever

**8.** Which file stream is used to write to a file?
a) `std::ifstream`
b) `std::ofstream`
c) `std::fstream` only, never `ofstream`
d) `std::cout`

**9.** What happens if you open an existing file with a plain `std::ofstream`?
a) New text is added to the end
b) The old contents are wiped
c) The file is locked and cannot be read
d) Nothing, the file is unchanged

**10.** Which keyword says a variable must not change after it is set?
a) `static`
b) `constexpr`
c) `const`
d) `auto`

## Part B - Short answer (30 marks, 6 each)

**1.** Explain the difference between a pointer and a reference. Give one situation where you would pick each one. (6 marks)

**2.** A student writes `int average = (80 + 90 + 70) / 3;` and gets 80 instead of 80.0. Explain why, and show the one-line fix. (6 marks)

**3.** What is the difference between scope and lifetime? Give a short example of a variable going out of scope. (6 marks)

**4.** Why should you check whether a file opened before you read from it or write to it? What goes wrong if you skip the check? (6 marks)

**5.** Write the output of this code, and explain each line in one sentence:

```cpp
#include <iostream>
int main() {
    int x = 3;
    int& r = x;
    r = 7;
    std::cout << x << " " << r << "\n";
    return 0;
}
```

## Part C - Coding tasks (40 marks)

**Task 1 - Even numbers and their sum (10 marks)**
Read an integer `n` from the user. Print all even numbers from 2 up to `n`, then print their sum. If `n` is less than 2, print `No even numbers in range.`

Example input `10`, output:

```text
2 4 6 8 10
Sum: 30
```

**Task 2 - Student record with file save (14 marks)**
Define a `Student` struct with a name (`std::string`), an age (`int`), and a GPA (`double`). Read one student from the user, print their details, then save them to `student.txt` in the format `name,age,gpa` on one line. Check that the file opened, and print an error if it did not.

**Task 3 - Word statistics (16 marks)**
Read a full sentence with `std::getline`. Print the number of words, the number of vowels (a, e, i, o, u, either case), and the longest word. If the sentence is empty, print `Empty sentence.` and stop.

Example input `I love C++ programming`, output:

```text
Words: 4
Vowels: 6
Longest word: programming
```

## Prev / Next

- Prev: [Basics README](README.md)
- Next: 02 - Object-Oriented Programming
