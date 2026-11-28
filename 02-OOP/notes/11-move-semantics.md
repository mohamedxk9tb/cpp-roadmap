# 11 - Move Semantics

## A real-life hook

You move house. You could copy every book into a new box, carry the box, and leave the old books behind. Or you could pick up the box itself and carry it. Same books, far less work. Move semantics is picking up the box.

Copying a big vector or string is the expensive version. Moving it steals the internal storage and leaves the old object empty but valid. That is faster, and for some types it is the only option, because they cannot be copied at all.

## The idea in one paragraph

An rvalue reference, written `&&`, binds to a temporary object, something about to die anyway. A move constructor takes an rvalue reference and steals its resources instead of copying them. `std::move` is a cast that says "treat this named object as a temporary, you may steal from it". It does not move anything by itself. The move constructor does the work. After a move, the source is in a valid but unspecified state: you may destroy it or assign to it, but do not read old values from it.

```cpp
#include <iostream>
#include <string>
#include <utility>
#include <vector>

class Buffer {
private:
    std::vector<int> data;

public:
    explicit Buffer(std::size_t size) : data(size, 0) {
        std::cout << "Built buffer of " << size << ".\n";
    }

    Buffer(const Buffer& other) : data(other.data) {
        std::cout << "Copied buffer of " << data.size() << ".\n";
    }

    Buffer(Buffer&& other) noexcept : data(std::move(other.data)) {
        std::cout << "Moved buffer.\n";
    }

    Buffer& operator=(const Buffer& other) {
        if (this != &other) {
            data = other.data;
        }
        std::cout << "Copy-assigned.\n";
        return *this;
    }

    Buffer& operator=(Buffer&& other) noexcept {
        if (this != &other) {
            data = std::move(other.data);
        }
        std::cout << "Move-assigned.\n";
        return *this;
    }

    std::size_t size() const {
        return data.size();
    }
};

Buffer makeBuffer() {
    return Buffer{1000};
}

int main() {
    Buffer a{100};
    Buffer b = a;
    std::cout << "b size: " << b.size() << "\n";

    Buffer c = std::move(a);
    std::cout << "c size: " << c.size() << "\n";
    std::cout << "a size after move: " << a.size() << "\n";

    Buffer d = makeBuffer();
    std::cout << "d size: " << d.size() << "\n";
}
```

Expected output (your last two lines may be shorter, see below):

```
Built buffer of 100.
Copied buffer of 100.
b size: 100
Moved buffer.
c size: 100
a size after move: 0
Built buffer of 1000.
d size: 1000
```

The exact last lines depend on the compiler. With copy elision, `makeBuffer` may build the object directly into `d` and print only "Built buffer of 1000." without a move at all. That is normal and good. Compilers are allowed to skip the copy or move when returning a local object. Either way, `d` ends up with 1000 elements. Do not be surprised by the shorter version. It means the compiler did the smartest thing.

### Walkthrough, line by line

- `Buffer(Buffer&& other) noexcept` is the move constructor. It moves `other.data` into the new object. Moving a vector is cheap: it hands over the internal pointer.
- `noexcept` matters. Containers like `std::vector` will only use your move constructor when it is `noexcept`, because a throwing move during a resize could lose data. Without it, the vector falls back to copying.
- `Buffer& operator=(Buffer&& other) noexcept` is the move assignment operator. It checks for self-assignment, moves the data, and returns `*this`.
- `Buffer b = a;` copies, because `a` is a named object, an lvalue. The compiler will not steal from something you might still use.
- `Buffer c = std::move(a);` moves, because `std::move(a)` casts `a` to an rvalue reference. After that, `a.size()` is 0. The vector inside `a` was emptied by the move. Do not rely on what is left in a moved-from object beyond "it is safe to destroy or reassign".
- `makeBuffer` returns by value. Modern C++ often elides that copy or move entirely.

## The Rule of Three, Five, and Zero

- Rule of Three: if you write a destructor, a copy constructor, or a copy assignment operator, you probably need all three.
- Rule of Five: add the move constructor and move assignment operator to that list.
- Rule of Zero: if you can avoid owning raw resources, do it. Use `std::string`, `std::vector`, and smart pointers as members, and the compiler-generated special functions are usually correct. Most of your classes should follow the Rule of Zero. Write the five functions only when your class directly owns a raw resource.

And the virtual destructor, one more time, because it belongs here too: if a class is meant to be a base class, give it a virtual destructor. Otherwise deleting a derived object through a base pointer skips the derived cleanup. That rule never goes away.

## A picture of it

```mermaid
sequenceDiagram
    participant A as Source (a)
    participant C as Target (c)
    A->>C: std::move(a)
    C->>C: take over the vector storage
    C-->>A: leave a empty but valid
```

Copy duplicates the storage. Move transfers the pointer to it.

## Common mistakes

1. **Using a moved-from object as if nothing happened.** It is valid, but its old values are gone. Read from it and you get surprises.
2. **Forgetting `noexcept` on the move operations.** The code compiles, but `std::vector` will copy instead of moving when it grows.
3. **Writing a move constructor that copies.** If the body copies the data member by member, it is a copy wearing a move costume. Use `std::move` on the members.
4. **Calling `std::move` on a `const` object.** A `const` object cannot be moved from, because moving changes the source. The compiler silently falls back to a copy.
5. **Writing all five special functions when the Rule of Zero would do.** If every member already manages itself, let the compiler generate them. Less code, fewer bugs.

## Practice

1. Add a `std::string name` to `Buffer` and move it in the move constructor too.
2. Remove `noexcept` and push many `Buffer` objects into a vector. Can you tell from the output whether copies or moves happened?
3. Write a class with a `unique_ptr` member. Can it be copied? Can it be moved? Why?

## Try it yourself

Work through [Task 11](../tasks/task11-move-semantics.md).
