# 02-OOP - Exam Solutions

## Part A - Answers

1. **b** - A class is a blueprint, an object is an instance of it.
2. **c** - protected.
3. **b** - The derived version runs. That is dynamic dispatch.
4. **b** - You cannot create objects of it directly. It is abstract.
5. **b** - When the object goes out of scope.
6. **c** - The linker reports an undefined reference. A non-constexpr static data member needs a definition outside the class.
7. **b** - `unique_ptr`. Start there, reach for `shared_ptr` only when ownership is genuinely shared.
8. **b** - It casts `x` to an rvalue reference so a move can happen. The move itself happens in the move constructor or move assignment operator.
9. **b** - If your members manage their own resources, let the compiler generate the special functions.
10. **b** - Because the compiler needs the full definition to generate each version when the template is used.

## Part B - Short answers

### 1. Encapsulation

Encapsulation hides an object's data behind a controlled interface. The data is private, and outside code reaches it only through public functions that can check what they are given.

Example: a `BankAccount` balance is private, and `withdraw` refuses an amount larger than the balance or a negative amount. Without that check, outside code could set the balance to any number, including a negative one, and the account would be in a state that should never exist.

### 2. Car and Engine

That is composition, not inheritance. A Car has an Engine, it is not an Engine. The deciding sentence is "a Car is an Engine", which sounds wrong. Inheritance is for "is a" relationships. Composition is for "has a" relationships, and a Car has an Engine.

### 3. Object slicing

Slicing happens when a derived object is copied into a base object by value, for example passing a `Circle` to a function that takes a `Shape` by value. The derived part is cut off, only the base part survives, and virtual calls inside that copy use the base version.

Avoid it by passing objects by reference or pointer (`const Shape&`, `Shape*`, or a smart pointer) whenever you want polymorphic behaviour.

### 4. RAII

RAII ties a resource's lifetime to an object's lifetime. The resource is acquired in the constructor and released in the destructor. Because the destructor runs automatically at scope exit, the resource is released even on an early return or an exception.

A resource besides memory: a file handle. Open it in the constructor, close it in the destructor, and the file is never left open by accident.

### 5. Rule of Three

You need a destructor, a copy constructor, and a copy assignment operator. If you write only the destructor, the compiler still generates a copy constructor and copy assignment operator that copy the pointer itself, not what it points to. Two objects then share one allocation, both destructors try to free it, and the program has a double free.

## Part C - Code

### C1 - Library book

```cpp
#include <iostream>
#include <string>

class Book {
private:
    std::string title;
    std::string author;
    bool isBorrowed = false;

public:
    Book(std::string t, std::string a) : title(t), author(a) {}

    std::string getTitle() const { return title; }
    std::string getAuthor() const { return author; }
    bool borrowed() const { return isBorrowed; }

    bool borrow() {
        if (isBorrowed) {
            return false;
        }
        isBorrowed = true;
        return true;
    }

    void returnBook() {
        isBorrowed = false;
    }

    friend std::ostream& operator<<(std::ostream& out, const Book& book) {
        out << book.title << " by " << book.author
            << (book.isBorrowed ? " [borrowed]" : " [available]");
        return out;
    }
};

int main() {
    Book b1{"Dune", "Frank Herbert"};
    Book b2{"1984", "George Orwell"};

    std::cout << b1 << "\n";
    if (b1.borrow()) {
        std::cout << "Borrowed Dune.\n";
    }
    if (!b1.borrow()) {
        std::cout << "Could not borrow Dune again.\n";
    }
    std::cout << b1 << "\n";
    std::cout << b2 << "\n";
}
```

Expected output:

```
Dune by Frank Herbert [available]
Borrowed Dune.
Could not borrow Dune again.
Dune by Frank Herbert [borrowed]
1984 by George Orwell [available]
```

### C2 - Shapes and polymorphism

```cpp
#include <iostream>
#include <memory>
#include <vector>

class Shape {
public:
    // Virtual so deleting a derived object through a Shape pointer
    // runs the derived destructor first, then this one.
    virtual ~Shape() = default;
    virtual double area() const = 0;
};

class Circle : public Shape {
private:
    double radius;

public:
    explicit Circle(double r) : radius(r) {}

    double area() const override {
        return 3.14159 * radius * radius;
    }
};

class Rectangle : public Shape {
private:
    double width;
    double height;

public:
    Rectangle(double w, double h) : width(w), height(h) {}

    double area() const override {
        return width * height;
    }
};

int main() {
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(3.0));
    shapes.push_back(std::make_unique<Rectangle>(4.0, 5.0));
    shapes.push_back(std::make_unique<Circle>(1.0));

    double total = 0.0;
    for (const auto& shape : shapes) {
        double a = shape->area();
        std::cout << "Area: " << a << "\n";
        total += a;
    }
    std::cout << "Total: " << total << "\n";
}
```

Expected output:

```
Area: 28.2743
Area: 20
Area: 3.14159
Total: 51.4159
```

### C3 - A movable log buffer

```cpp
#include <iostream>
#include <string>
#include <utility>
#include <vector>

class Log {
private:
    std::vector<std::string> messages;

public:
    Log() = default;

    Log(Log&& other) noexcept : messages(std::move(other.messages)) {}

    Log& operator=(Log&& other) noexcept {
        if (this != &other) {
            messages = std::move(other.messages);
        }
        return *this;
    }

    // No copy constructor or copy assignment operator is declared.
    // The move constructor above suppresses the implicit copy
    // constructor, and the move assignment operator suppresses the
    // implicit copy assignment operator, so Log cannot be copied.
    // That is a reasonable choice here: a log is a growing record
    // that is handed over, not duplicated, and copying a large log
    // by accident would be expensive.

    void add(std::string message) {
        messages.push_back(std::move(message));
    }

    std::size_t size() const {
        return messages.size();
    }
};

int main() {
    Log first;
    first.add("Started.");
    first.add("Loaded data.");
    first.add("Done.");

    Log second = std::move(first);
    std::cout << "First size after move: " << first.size() << "\n";
    std::cout << "Second size: " << second.size() << "\n";
}
```

Expected output:

```
First size after move: 0
Second size: 3
```

Comment on the move: after `std::move(first)`, the messages vector inside `first` was emptied by the move, so `first.size()` is 0. The first log is still valid, it can be destroyed or assigned to, but its old messages now live in `second`. Copying is disabled because declaring a move constructor suppresses the implicit copy constructor, and declaring a move assignment operator suppresses the implicit copy assignment operator. That matches the design: logs are handed over, not duplicated.
