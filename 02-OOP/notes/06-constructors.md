# 06 - Constructors

## A real-life hook

A new bank account should never start in a broken state: no owner, negative balance, garbage data. A constructor is the setup step that runs the moment an object is created. It makes sure the object starts valid.

Think of it as the difference between handing someone a flat-pack shelf with no instructions, and handing them a shelf that is already assembled.

## The idea in one paragraph

A constructor has the same name as the class and no return type. It runs once, at creation. There are several kinds: a default constructor with no arguments, a parameterized constructor, a copy constructor, and a move constructor (note 11 covers move properly). Use the initializer list to set members before the body runs. That matters for `const` members and references, which cannot be assigned in the body at all.

```cpp
#include <iostream>
#include <string>

class Book {
private:
    std::string title;
    std::string author;
    int pages = 0;

public:
    Book() : title("Untitled"), author("Unknown"), pages(0) {
        std::cout << "Default book created.\n";
    }

    Book(std::string t, std::string a, int p)
        : title(t), author(a), pages(p) {
        if (pages < 0) {
            pages = 0;
        }
    }

    Book(const Book& other)
        : title(other.title), author(other.author), pages(other.pages) {
        std::cout << "Copied: " << title << "\n";
    }

    void print() const {
        std::cout << title << " by " << author
                  << " (" << pages << " pages)\n";
    }
};

int main() {
    Book b1;
    b1.print();

    Book b2{"Dune", "Frank Herbert", 412};
    b2.print();

    Book b3 = b2;
    b3.print();
}
```

Expected output:

```
Default book created.
Untitled by Unknown (0 pages)
Dune by Frank Herbert (412 pages)
Copied: Dune
Dune by Frank Herbert (412 pages)
```

### Walkthrough, line by line

- `Book()` is the default constructor. It runs for `Book b1;` and gives every field a sane value.
- `Book(std::string t, std::string a, int p)` is the parameterized constructor. The part after the colon is the initializer list. Members are set there, before the body runs.
- The body of the parameterized constructor only fixes one thing: a negative page count becomes 0. Validation belongs here, at the door, not scattered around the program.
- `Book(const Book& other)` is the copy constructor. It runs for `Book b3 = b2;`. It copies each field from the other book.
- `Book b3 = b2;` looks like assignment, but it is construction. The copy constructor runs, not the assignment operator. That distinction trips up a lot of people, me included.
- If you write any constructor yourself, the compiler stops making a default one for you. That is why `Book b1;` would fail if the default constructor above were deleted.

One more rule worth memorizing: prefer the initializer list over assignment in the body. For plain `int` members the difference is small. For `std::string` members and `const` members, the list avoids a wasted default construction plus an assignment, and for `const` members it is the only way that works.

## A picture of it

```mermaid
sequenceDiagram
    participant Main
    participant Book
    Main->>Book: Book{"Dune", ...}
    Book->>Book: initializer list sets members
    Book->>Book: body validates pages
    Book-->>Main: ready object
```

Construction is a short sequence: allocate, initialize members in order, run the body, hand back a ready object.

## Common mistakes

1. **Assigning in the body instead of the initializer list.** It works, but it is slower, and it fails for `const` members and references.
2. **Writing a constructor and losing the default one.** Add `Book() = default;` if you still want a default, or write one yourself.
3. **A copy constructor that copies a pointer instead of what it points to.** That is a shallow copy, and it leads to two objects freeing the same memory. Notes 10 and 11 deal with this properly.
4. **Heavy work in a constructor.** A constructor should set up the object. Reading a file or connecting to a network inside one makes errors hard to handle, because constructors have no return value.

## Practice

1. Add a constructor to `Book` that takes only a title and sets the author to "Unknown" and pages to 0.
2. What happens if you delete the copy constructor and write `Book b3 = b2;`? Try it.
3. Add a `const std::string isbn;` member. Can you set it in the body? What fixes it?

## Try it yourself

Work through [Task 6](../tasks/task6-constructors.md).
