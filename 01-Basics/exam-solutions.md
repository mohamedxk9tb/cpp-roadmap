# Exam Solutions - 01 Basics

## Part A - Multiple choice

| Q | Answer | Why |
|---|--------|-----|
| 1 | **b) 0** | C++ arrays are zero-indexed. The first element is at index 0, the last at size minus 1. |
| 2 | **b) 2** | Both sides are `int`, so the division is integer division and the fraction is dropped. |
| 3 | **b) `==`** | A single `=` assigns a value. `==` compares. Mixing them up is a classic bug. |
| 4 | **b) `p` points to nothing yet** | `nullptr` is the safe empty value for a pointer. It is not the same as pointing at the integer 0. |
| 5 | **b) `int& r = x;`** | The `&` in a declaration makes a reference, an alias for `x`. |
| 6 | **b) 3.5** | The cast turns 7 into 7.0 before the division, so the division is floating point. |
| 7 | **b) 5** | `i` runs 0, 1, 2, 3, 4. Five values, five rounds. |
| 8 | **b) `std::ofstream`** | Output file stream, for writing. `ifstream` is for reading. |
| 9 | **b) The old contents are wiped** | Plain `ofstream` truncates the file. Use `std::ios::app` to append instead. |
| 10 | **c) `const`** | `const` forbids changes after initialisation. `constexpr` is the compile-time version. |

## Part B - Short answer

**1. Pointer vs reference (6 marks)**

A pointer holds a memory address. You can reseat it to a different variable, it can be empty (`nullptr`), and you follow it with `*`. A reference is an alias, another name for the same variable. It must be initialised at creation, it cannot be reseated, it cannot be empty, and you use it like a normal variable.

Pick a pointer when the target might not exist, or when you need to change which variable you point at, for example walking through an array or handling optional data. Pick a reference for function parameters, when you want to share a value without copying it and without the punctuation of pointers, for example `void addBonus(int& score)`.

**2. Integer division average (6 marks)**

`(80 + 90 + 70)` is 240, an integer. Dividing by 3, also an integer, gives integer division, 80, and the `.0` never appears because the fraction is dropped before the result is stored. Fix it by casting before the division:

```cpp
#include <iostream>

int main() {
    double average = static_cast<double>(80 + 90 + 70) / 3;
    std::cout << "Average: " << average << "\n";
    return 0;
}
```

Casting after the division, `static_cast<double>((80 + 90 + 70) / 3)`, does not help, because the division has already lost the fraction.

**3. Scope vs lifetime (6 marks)**

Scope is where a name is visible in the code. Lifetime is how long the storage behind the name actually lives. A variable declared inside a block is visible only inside that block, and its storage dies at the closing brace.

```cpp
#include <iostream>

int main() {
    int y = 0;
    if (true) {
        int z = 20;
        y = z;
        std::cout << "Inside the block, z is " << z << "\n";
    }
    std::cout << "Outside the block, y is " << y << "\n";
    // std::cout << z; would fail here: z is out of scope after the block
    return 0;
}
```

`z` cannot be used after the block, because its scope ended there and its lifetime ended with it. That is why the program copies `z` into `y`, which lives in the wider scope, before the block ends.

**4. Checking a file opened (6 marks)**

Opening a file can fail: the file may not exist, the path may be wrong, or the folder may be read-only. If you skip the check, every read returns nothing and every write silently does nothing, and the program carries on as if it worked. The user sees empty output or a missing file and has no idea why. Checking `if (!inFile)` or `if (!outFile)` right after opening lets you print a clear error and exit cleanly instead of failing silently.

**5. Code output (6 marks)**

Output:

```text
7 7
```

`int& r = x;` makes `r` an alias for `x`, so they share one box. `r = 7;` writes 7 into that shared box, which changes `x` as well. Printing `x` and `r` therefore prints 7 twice.

## Part C - Coding tasks

### Task 1 - Even numbers and their sum (10 marks)

```cpp
#include <iostream>

int main() {
    int n = 0;
    std::cout << "Enter n: ";
    if (!(std::cin >> n)) {
        std::cout << "Invalid input.\n";
        return 1;
    }

    if (n < 2) {
        std::cout << "No even numbers in range.\n";
        return 0;
    }

    int sum = 0;
    for (int i = 2; i <= n; i += 2) {
        std::cout << i << " ";
        sum += i;
    }
    std::cout << "\nSum: " << sum << "\n";
    return 0;
}
```

Marking: input and validation 2, loop printing evens 4, correct sum 2, edge case for n under 2 is 2.

### Task 2 - Student record with file save (14 marks)

```cpp
#include <fstream>
#include <iostream>
#include <string>

struct Student {
    std::string name;
    int age = 0;
    double gpa = 0.0;
};

int main() {
    Student s;

    std::cout << "Enter name: ";
    std::getline(std::cin, s.name);
    std::cout << "Enter age: ";
    if (!(std::cin >> s.age)) {
        std::cout << "Invalid age.\n";
        return 1;
    }
    std::cout << "Enter GPA: ";
    if (!(std::cin >> s.gpa)) {
        std::cout << "Invalid GPA.\n";
        return 1;
    }

    std::cout << "Name: " << s.name << ", age " << s.age << ", GPA " << s.gpa << "\n";

    std::ofstream outFile("student.txt");
    if (!outFile) {
        std::cout << "Could not open student.txt for writing.\n";
        return 1;
    }
    outFile << s.name << "," << s.age << "," << s.gpa << "\n";
    outFile.close();
    std::cout << "Saved to student.txt\n";
    return 0;
}
```

Marking: struct definition 3, reading input 3, printing details 2, file open check 3, correct file format 3.

### Task 3 - Word statistics (16 marks)

```cpp
#include <cctype>
#include <iostream>
#include <string>

bool isVowel(char c) {
    char lower = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return lower == 'a' || lower == 'e' || lower == 'i' || lower == 'o' || lower == 'u';
}

int main() {
    std::string sentence;
    std::cout << "Enter a sentence: ";
    std::getline(std::cin, sentence);

    if (sentence.empty()) {
        std::cout << "Empty sentence.\n";
        return 0;
    }

    int words = 0;
    int vowels = 0;
    std::string longest;
    std::string current;

    for (std::size_t i = 0; i <= sentence.length(); ++i) {
        char c = (i < sentence.length()) ? sentence[i] : ' ';
        if (c == ' ' || c == '\t') {
            if (!current.empty()) {
                ++words;
                if (current.length() > longest.length()) {
                    longest = current;
                }
                current.clear();
            }
        } else {
            current += c;
            if (isVowel(c)) {
                ++vowels;
            }
        }
    }

    std::cout << "Words: " << words << "\n";
    std::cout << "Vowels: " << vowels << "\n";
    std::cout << "Longest word: " << longest << "\n";
    return 0;
}
```

Marking: empty check 2, word count 5, vowel count 4, longest word 5. A solution that counts words by counting spaces plus one gets partial marks if it handles the empty case, but it loses marks on double spaces, which is why the word-by-word scan above is the full-marks approach.

---

[Back to exam](exam.md) | [Basics README](README.md)
