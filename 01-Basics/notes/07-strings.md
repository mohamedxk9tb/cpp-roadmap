# 07 - Strings

## A real-life hook

Names, passwords, messages, file paths, search queries. Almost every program that talks to a human spends most of its time handling text. In C, text was a painful array of characters with a zero at the end. In C++, `std::string` hides that pain and gives you a proper object with useful tools built in.

If you have used strings in Python, most of this will feel familiar. The syntax is different, but the ideas are the same: join them, slice them, search them, change them.

## Creating and joining strings

```cpp
#include <iostream>
#include <string>

int main() {
    std::string first = "Mohamed";
    std::string last = "Kotb";
    std::string full = first + " " + last;

    std::cout << full << "\n";
    std::cout << "Length: " << full.length() << "\n";
    std::cout << "First letter: " << full[0] << "\n";
    std::cout << "Last letter: " << full[full.length() - 1] << "\n";
    return 0;
}
```

`+` joins strings. `.length()` tells you how many characters there are, and `.size()` does the same thing. Pick one and be consistent. `full[0]` reaches a single character by index, just like an array, because a string behaves a lot like one. The last character is at `length() - 1`, not `length()`, for the same zero-index reason as arrays.

Expected output:

```text
Mohamed Kotb
Length: 12
First letter: M
Last letter: b
```

## Comparing strings

```cpp
#include <iostream>
#include <string>

int main() {
    std::string password = "secret123";
    std::string attempt = "secret123";

    if (password == attempt) {
        std::cout << "Access granted.\n";
    } else {
        std::cout << "Wrong password.\n";
    }

    std::string a = "apple";
    std::string b = "banana";
    if (a < b) {
        std::cout << "apple comes first alphabetically.\n";
    }
    return 0;
}
```

`==` on strings compares the actual text, not the addresses. That is different from C-style character arrays, where `==` compares pointers and almost never does what you want. `<` compares alphabetically, using character codes. It works for sorting, but remember it is case-sensitive: uppercase letters sort before lowercase ones.

Expected output:

```text
Access granted.
apple comes first alphabetically.
```

## Searching and changing text

```cpp
#include <iostream>
#include <string>

int main() {
    std::string sentence = "I love C++ programming";

    std::size_t pos = sentence.find("C++");
    if (pos != std::string::npos) {
        std::cout << "Found C++ at position " << pos << "\n";
    }

    std::string part = sentence.substr(7, 3);
    std::cout << "Substring: " << part << "\n";

    sentence.replace(7, 3, "Python");
    std::cout << "After replace: " << sentence << "\n";

    sentence += "!";
    std::cout << sentence << "\n";
    return 0;
}
```

`find` returns the position of the match, or `std::string::npos` when there is no match. Always check for `npos` before using the position. `substr(7, 3)` takes three characters starting at index 7. `replace(7, 3, "Python")` swaps those three characters for a new word. `+=` appends to the end.

Expected output:

```text
Found C++ at position 7
Substring: C++
After replace: I love Python programming
I love Python programming!
```

## Reading a whole line

This connects back to note 06. `cin >>` stops at a space, `getline` does not.

```cpp
#include <iostream>
#include <string>

int main() {
    std::string line;
    std::cout << "Type a sentence: ";
    std::getline(std::cin, line);
    std::cout << "You typed " << line.length() << " characters.\n";
    return 0;
}
```

Sample run:

```text
Type a sentence: Hello there, friend
You typed 19 characters.
```

## Flow

```mermaid
flowchart LR
    A["string s = hello"] --> B["s.length() = 5"]
    B --> C["s.find l = 2"]
    C --> D["s.substr 1,3 = ell"]
    D --> E["s + ! = hello!"]
```

## Common mistakes

**Forgetting `#include <string>`.** Some compilers let you get away with it because another header pulls it in. Then the code breaks on a different machine. Include it yourself, every time.

**Using `==` on C-style strings.** If you ever see `char name[] = "Sara";`, comparing it with `==` compares addresses. Use `std::string` and the problem goes away.

**Off by one with `substr` and indexes.** The second argument to `substr` is a length, not an end position. `substr(2, 4)` takes four characters starting at 2. Mixing those up gives you the wrong slice.

**Treating `find` result as an int.** It returns `std::size_t`, an unsigned type. Comparing it to -1 does not work the way you expect. Compare to `std::string::npos`.

## Thinking questions

- Why does `std::string` make `==` work on text when plain character arrays do not?
- What does `find` return when the text appears twice? How would you find the second one?
- When would you store text as a string, and when would a single `char` be enough?

## Practice

1. Ask for a sentence, count how many words it has by counting spaces, and print the count.
2. Ask for a word, print it reversed using a loop over its indexes.
3. Check if a word is a palindrome, ignoring case, by comparing it with its reverse.

## Task

Do [Task 7](../tasks/task7.md) - a word counter and reverser.
