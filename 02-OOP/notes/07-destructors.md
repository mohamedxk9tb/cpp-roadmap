# 07 - Destructors

## A real-life hook

You open a file, read it, and close it. You borrow a library book and return it. Every resource you take, you give back. A destructor is the "give it back" step for an object. It runs automatically when the object dies: when it goes out of scope, or when it is deleted.

I once wrote a small logger that opened a file in the constructor and never closed it. After a few hundred runs the program could not open new files. The fix was five lines in a destructor.

## The idea in one paragraph

A destructor has the same name as the class with a `~` in front, takes no arguments, and returns nothing. It runs automatically, in reverse order of construction. It is where you release memory, close files, and clean up anything the object owns. If a class owns a raw pointer, it almost certainly needs a destructor, a copy constructor, and a copy assignment operator. That trio is the Rule of Three, and note 11 extends it to the Rule of Five.

```cpp
#include <iostream>
#include <string>

class FileLogger {
private:
    std::string name;

public:
    explicit FileLogger(std::string n) : name(n) {
        std::cout << "Logger " << name << " opened.\n";
    }

    ~FileLogger() {
        std::cout << "Logger " << name << " closed.\n";
    }

    void log(const std::string& message) const {
        std::cout << "[" << name << "] " << message << "\n";
    }
};

void doWork() {
    FileLogger logger{"work"};
    logger.log("starting");
    logger.log("done");
}

int main() {
    std::cout << "Before scope.\n";
    doWork();
    std::cout << "After scope.\n";
}
```

Expected output:

```
Before scope.
Logger work opened.
[work] starting
[work] done
Logger work closed.
After scope.
```

### Walkthrough, line by line

- `~FileLogger()` is the destructor. It prints a message here so you can see when it runs. In real code it would close a file or free memory.
- `doWork` creates a `FileLogger` on the stack. The object lives only inside that function.
- When `doWork` returns, the object goes out of scope. The destructor runs automatically. You never call it yourself.
- The output order tells the story: opened, used, closed, then the program continues. The cleanup happens even if the function returns early.
- If the object had been created with `new`, the destructor would only run when you call `delete`. Forgetting `delete` means the destructor never runs. That is one more reason smart pointers (note 10) are the safer default.

Destruction order matters too. Members are destroyed in reverse order of their declaration. Base class destructors run after derived class destructors. That is why a virtual destructor in a base class matters: deleting through a base pointer must run the derived destructor first, then the base one.

## A picture of it

```mermaid
sequenceDiagram
    participant Main
    participant Logger
    Main->>Logger: create in doWork
    Logger->>Logger: constructor runs
    Main->>Logger: log messages
    Logger->>Logger: destructor runs at scope exit
    Logger-->>Main: cleaned up
```

Stack objects clean themselves up. That is the whole appeal of RAII, which note 10 explores in full.

## Common mistakes

1. **Calling the destructor yourself.** Almost never do this. Let scope or `delete` trigger it.
2. **A non-virtual destructor in a base class.** Delete a derived object through a base pointer and the derived cleanup is skipped. Make base destructors virtual.
3. **Doing work that can throw in a destructor.** Destructors run during cleanup, sometimes while another exception is already flying. A throwing destructor can end the program. Keep destructors simple and non-throwing.
4. **Forgetting the destructor when you own a raw pointer.** If the constructor calls `new`, the destructor must call `delete`. Better still, let a smart pointer own it, and you may not need a destructor at all.

## Practice

1. Add a second logger inside `doWork` and watch the order the destructors run in.
2. Create a `FileLogger` with `new` and forget `delete`. What is missing from the output?
3. Make a class that holds a raw `int*` allocated in the constructor. Write the destructor. Then rewrite it with `std::unique_ptr<int>` and notice the destructor disappears.

## Try it yourself

Work through [Task 7](../tasks/task7-destructors.md).
