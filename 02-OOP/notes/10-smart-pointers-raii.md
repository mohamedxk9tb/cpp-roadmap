# 10 - Smart Pointers and RAII

## A real-life hook

You borrow a shared bike, ride it, and return it to the dock. You do not keep it in your room forever, and you do not throw it away while someone else is riding it. Memory should work the same way: someone owns it, and when the last user is done, it goes back.

Raw `new` and `delete` are the manual version of that. You have to remember every return. Smart pointers remember for you.

![Smart pointers diagram](../../assets/oop/smart-pointers.svg)
![RAII diagram](../../assets/oop/raii.svg)

## The idea in one paragraph

RAII means Resource Acquisition Is Initialization. A resource is acquired in a constructor and released in a destructor. Because destructors run automatically at scope exit, the resource is released even if the function returns early or throws. A smart pointer is RAII applied to memory: it owns a heap object and deletes it when the pointer itself dies. `unique_ptr` means one owner only. `shared_ptr` means several owners, and the object dies when the last one goes away. `weak_ptr` watches a shared object without owning it, which breaks reference cycles.

```cpp
#include <iostream>
#include <memory>
#include <string>

class Report {
private:
    std::string title;

public:
    explicit Report(std::string t) : title(t) {
        std::cout << "Report " << title << " created.\n";
    }

    ~Report() {
        std::cout << "Report " << title << " destroyed.\n";
    }

    void print() const {
        std::cout << "Reading " << title << ".\n";
    }
};

void useUnique() {
    auto report = std::make_unique<Report>("Grades");
    report->print();
}

void useShared() {
    auto a = std::make_shared<Report>("Budget");
    {
        auto b = a;
        std::cout << "Owners: " << a.use_count() << "\n";
        b->print();
    }
    std::cout << "Owners after block: " << a.use_count() << "\n";
}

int main() {
    std::cout << "--- unique_ptr ---\n";
    useUnique();
    std::cout << "--- shared_ptr ---\n";
    useShared();
    std::cout << "--- weak_ptr ---\n";
    std::weak_ptr<Report> watcher;
    {
        auto owner = std::make_shared<Report>("Plan");
        watcher = owner;
        if (auto locked = watcher.lock()) {
            locked->print();
        }
    }
    if (watcher.expired()) {
        std::cout << "The report is gone, watcher knows it.\n";
    }
}
```

Expected output:

```
--- unique_ptr ---
Report Grades created.
Reading Grades.
Report Grades destroyed.
--- shared_ptr ---
Report Budget created.
Owners: 2
Reading Budget.
Owners after block: 1
Report Budget destroyed.
--- weak_ptr ---
Report Plan created.
Reading Plan.
Report Plan destroyed.
The report is gone, watcher knows it.
```

### Walkthrough, line by line

- `std::make_unique<Report>("Grades")` creates the object and the owning pointer in one step. Prefer `make_unique` over raw `new`. It is shorter, safer, and there is no moment where the pointer exists but the object is not yet owned.
- `report->print()` uses the pointer like a raw pointer. The syntax is the same on purpose.
- When `useUnique` returns, `report` dies, and its destructor deletes the `Report`. You never write `delete`. There is no `delete` in this whole program.
- `std::make_shared<Report>("Budget")` is the shared version. Copying `a` into `b` does not copy the report. It adds an owner. `use_count()` shows 2 inside the block and 1 after it.
- The report is destroyed only when the last owner, `a`, dies at the end of `useShared`.
- `std::weak_ptr<Report> watcher` does not own anything. Assigning `owner` to it does not raise the count. `watcher.lock()` gives you a temporary `shared_ptr` if the object still lives, or nothing if it is gone. `expired()` tells you the truth without crashing.
- Why does `weak_ptr` exist at all? Two objects that hold `shared_ptr` to each other will never die, because each one keeps the other alive. That is a cycle. Make one side a `weak_ptr` and the cycle breaks.

Why is raw `new` and `delete` usually wrong now? Because every `new` is a promise to write a matching `delete` on every path out of the function, including the exception path. People break that promise. Smart pointers keep it for you. Use raw `new` only when a library forces you to, and wrap the result in a smart pointer right away.

## A picture of it

```mermaid
classDiagram
    class unique_ptr {
        -owns one object
        -cannot copy
        +can move
    }
    class shared_ptr {
        -owns with others
        -reference count
        +can copy
    }
    class weak_ptr {
        -watches only
        -no ownership
        +lock() to use
    }
```

One owner, many owners, and a watcher. Pick the one that matches the real ownership in your program.

## Common mistakes

1. **Mixing raw and smart pointers to the same object.** Two `unique_ptr` objects owning the same raw pointer will both try to delete it. One owner, one pointer.
2. **Using `shared_ptr` everywhere by default.** Start with `unique_ptr`. Reach for `shared_ptr` only when the ownership really is shared. Shared ownership is harder to reason about.
3. **Creating a cycle with `shared_ptr`.** Parent holds child, child holds parent, neither dies. Use `weak_ptr` on the way back up.
4. **Calling `.get()` and deleting the result.** `.get()` borrows the raw pointer for a moment. Deleting it breaks the smart pointer's ownership.
5. **Forgetting `lock()` on a `weak_ptr`.** A `weak_ptr` cannot be used directly. Lock it, check the result, then use it.

## Practice

1. Rewrite a class that used `new` and `delete` with `unique_ptr` instead. How many lines disappear?
2. Write a small `Node` struct where a parent holds `shared_ptr` to children and each child holds `weak_ptr` to the parent. Print the counts.
3. What happens if you copy a `unique_ptr`? Try it and read the error. Then move it with `std::move` instead.

## Try it yourself

Work through [Task 10](../tasks/task10-smart-pointers.md).
