# 13 - File I/O

## A real-life hook

A program that forgets everything when it closes is a goldfish. You enter your scores, close the window, and they are gone. Files are how programs remember. A game saves your progress, a notes app saves your notes, a login system checks a file to see if you exist. Without files, every run starts from zero.

File I/O in C++ uses streams, just like `cout` and `cin`. Output to a file is an `ofstream`. Input from a file is an `ifstream`. One that does both is an `fstream`. The ideas are the same as note 06, only the destination changes.

![File I/O flow](../../assets/basics/file-io.svg)

## Writing a file

```cpp
#include <fstream>
#include <iostream>
#include <string>

int main() {
    std::ofstream outFile("notes.txt");

    if (!outFile) {
        std::cout << "Could not open notes.txt for writing.\n";
        return 1;
    }

    outFile << "Hello, file!\n";
    outFile << "Second line.\n";
    outFile << "Score: " << 95 << "\n";

    outFile.close();
    std::cout << "Wrote notes.txt\n";
    return 0;
}
```

`std::ofstream outFile("notes.txt");` opens the file for writing, creating it if it does not exist, and wiping its old contents if it does. That wiping is worth remembering. Opening an existing file for writing does not append. It starts fresh. The `if (!outFile)` check is not optional decoration. If the file cannot be created, maybe the folder is read-only, the stream fails and every write after it silently does nothing. Check it, every time. `outFile << ...` works just like `cout`. `close()` finishes the file and flushes the last data. The file closes automatically when `outFile` goes out of scope too, but closing it yourself makes the intent clear.

Expected output:

```text
Wrote notes.txt
```

And `notes.txt` now contains:

```text
Hello, file!
Second line.
Score: 95
```

## Reading a file

```cpp
#include <fstream>
#include <iostream>
#include <string>

int main() {
    std::ifstream inFile("notes.txt");

    if (!inFile) {
        std::cout << "Could not open notes.txt for reading.\n";
        return 1;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        std::cout << "Read: " << line << "\n";
    }

    inFile.close();
    return 0;
}
```

`std::getline(inFile, line)` reads one line at a time and returns false at the end of the file, so the `while` loop stops cleanly. This is the standard reading pattern. Do not write `while (!inFile.eof())` and then read inside. That checks the end flag before the read, so the last line gets processed twice. The `getline` in the condition is the correct shape, and it is worth memorising.

Expected output, reading the file from the previous example:

```text
Read: Hello, file!
Read: Second line.
Read: Score: 95
```

## Appending instead of overwriting

```cpp
#include <fstream>
#include <iostream>

int main() {
    std::ofstream outFile("notes.txt", std::ios::app);

    if (!outFile) {
        std::cout << "Could not open notes.txt for appending.\n";
        return 1;
    }

    outFile << "Appended line.\n";
    outFile.close();
    std::cout << "Appended.\n";
    return 0;
}
```

`std::ios::app` opens the file in append mode. New lines go at the end, old lines stay. Logs and save files almost always want append mode. The default mode without it truncates, which is the right choice when you are rewriting a whole save, and a disaster when you meant to add one line to a log.

## Reading numbers and handling errors

```cpp
#include <fstream>
#include <iostream>
#include <string>

int main() {
    std::ifstream inFile("scores.txt");

    if (!inFile) {
        std::cout << "scores.txt not found. Check the file name and folder.\n";
        return 1;
    }

    int score = 0;
    int total = 0;
    int count = 0;

    while (inFile >> score) {
        total += score;
        ++count;
    }

    if (count == 0) {
        std::cout << "File was empty or had no numbers.\n";
        return 0;
    }

    std::cout << "Read " << count << " scores.\n";
    std::cout << "Average: " << static_cast<double>(total) / count << "\n";
    return 0;
}
```

`inFile >> score` reads numbers separated by spaces or newlines, and stops when the data runs out or is not a number. Checking `count == 0` before dividing saves you from a division by zero. That is error handling in miniature: check the open, check the read, check the result before you use it.

If `scores.txt` contains `80 90 70`, the output is:

```text
Read 3 scores.
Average: 80
```

## Flow

```mermaid
flowchart TD
    A[Open file] --> B{Opened OK?}
    B -- No --> C[Print error, return 1]
    B -- Yes --> D[Read or write]
    D --> E{More data?}
    E -- Yes --> D
    E -- No --> F[Close file]
    F --> G[End]
```

## Common mistakes

**Forgetting to check if the file opened.** The program runs, prints nothing, and you assume the logic is broken. The file was never opened. Check first, always.

**Wrong path.** The file opens relative to where you run the program, not where the source file lives. Running from a different folder breaks the path. Print the working directory or use a clear relative path when you test.

**Truncating when you meant to append.** Default `ofstream` wipes the file. If your log keeps losing old lines, check the open mode.

**The `eof()` loop bug.** `while (!inFile.eof())` processes the last line twice. Use the read itself as the loop condition.

**Forgetting that writing is buffered.** Data may sit in a buffer until you close the file or flush it. Close the file before you try to read it back in the same program, or the reader may see an incomplete file.

## Thinking questions

- Why does opening a file for writing wipe it, while opening for appending does not? When would you want each one?
- What should a program do when the file it needs does not exist: create it, ask the user, or exit with an error? Does the answer change for a save file versus a settings file?
- How would you store a list of students in a file so you can read it back later? One line per student, or something else?

## Practice

1. Write a program that asks for five names and saves them to `names.txt`, one per line, then a second program that reads them back and prints them numbered.
2. Save ten numbers to a file, read them back, and print the largest and the average.
3. Make a tiny diary: each run appends one line with the date and a message to `diary.txt`. Run it three times and check the file.

## Task

Do [Task 13](../tasks/task13-file-io.md) - a scores file that saves and loads.
