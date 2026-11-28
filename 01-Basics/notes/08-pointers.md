# 08 - Pointers

## A real-life hook

You want a friend to find your house. You could describe the house brick by brick, or you could just send the address. The address is small, the house is big, and the address still gets them to the exact place.

A pointer is an address. It is a variable that stores the memory address of another variable, instead of storing the value itself. That sounds abstract until you need it, and then suddenly it is everywhere: function arguments you want to change, big objects you do not want to copy, and data structures that link to each other.

Take your time here. Pointers are the note people reread most, and that is normal.

![Pointer diagram](../../assets/basics/pointer.gif)

## Address-of and dereference

Two operators do almost all the work. `&` gives you the address of a variable. `*` follows a pointer to the value at that address.

```cpp
#include <iostream>

int main() {
    int age = 20;
    int* ptr = &age;

    std::cout << "Value of age: " << age << "\n";
    std::cout << "Address of age: " << &age << "\n";
    std::cout << "Pointer holds: " << ptr << "\n";
    std::cout << "Value through pointer: " << *ptr << "\n";

    *ptr = 21;
    std::cout << "Age after change through pointer: " << age << "\n";
    return 0;
}
```

`int* ptr = &age;` creates a pointer to an integer and stores the address of `age` in it. The `*` in the declaration means "pointer to int", not multiplication. `*ptr` later means "go to the address and get the value". Changing `*ptr` changes `age` itself, because both names reach the same box in memory. That is the key sentence of this note. Read it twice.

Expected output (addresses will differ on your machine, which is fine):

```text
Value of age: 20
Address of age: 0x7ffde4a1b2c
Pointer holds: 0x7ffde4a1b2c
Value through pointer: 20
Age after change through pointer: 21
```

## Pointers and functions

Passing by value copies the argument, so the function cannot change the original. Passing a pointer lets it change the original, because the function receives the address.

```cpp
#include <iostream>

void doubleValue(int* n) {
    *n = *n * 2;
}

int main() {
    int x = 5;
    doubleValue(&x);
    std::cout << "x is now " << x << "\n";
    return 0;
}
```

`doubleValue(&x)` hands over the address of `x`. Inside, `*n = *n * 2;` reads the value at that address, doubles it, and writes it back. Expected output: `x is now 10`. Note 09 shows a cleaner way to do this with references, but pointers are the mechanism underneath, so learn them first.

## nullptr, the safe empty pointer

A pointer that points nowhere is dangerous. An uninitialised pointer points to a random address, and following it can crash your program or corrupt memory. `nullptr` is the honest way to say "this points to nothing yet".

```cpp
#include <iostream>

int main() {
    int* ptr = nullptr;

    if (ptr == nullptr) {
        std::cout << "Pointer is empty, nothing to follow.\n";
    }

    int value = 42;
    ptr = &value;
    if (ptr != nullptr) {
        std::cout << "Now it points to " << *ptr << "\n";
    }
    return 0;
}
```

Always check a pointer against `nullptr` before you dereference it when there is any chance it could be empty. The old `NULL` and plain `0` still appear in old code, but `nullptr` is clearer and safer in modern C++.

Expected output:

```text
Pointer is empty, nothing to follow.
Now it points to 42
```

## Pointers and arrays

An array name behaves a lot like a pointer to its first element. That is not a coincidence. It is how C++ is built.

```cpp
#include <iostream>

int main() {
    int scores[3] = {10, 20, 30};
    int* p = scores;

    std::cout << *p << "\n";
    std::cout << *(p + 1) << "\n";
    std::cout << p[2] << "\n";
    return 0;
}
```

`p + 1` moves to the next integer, not the next byte. Pointer arithmetic knows the size of the type, so it steps by `sizeof(int)` each time. `p[2]` works too, because indexing is pointer arithmetic in disguise. Expected output:

```text
10
20
30
```

## Flow

```mermaid
flowchart TD
    A["int age = 20<br/>at address 0x100"] --> B["int* ptr = &age"]
    B --> C["ptr holds 0x100"]
    C --> D["*ptr reads 20"]
    D --> E["*ptr = 21 changes age"]
    E --> F["age is now 21"]
```

## Common mistakes

**Dereferencing an uninitialised pointer.** `int* p; *p = 5;` writes to a random address. Always initialise, even if it is just to `nullptr`.

**Dangling pointers.** A pointer to a variable that has gone out of scope points to memory that is no longer yours. The variable dies, the pointer does not know. Scope and lifetime are covered properly in note 12.

**Confusing `*` in a declaration with `*` in use.** `int* p = &x;` declares a pointer. `*p = 5;` follows it. Same symbol, two jobs. Read the context.

**Forgetting `&` when calling a pointer function.** `doubleValue(x)` passes a copy of the value, not the address, and will not compile when the function expects `int*`. The call site needs `&x`.

**Using a pointer after `delete`.** In this section we do not allocate with `new` much, but when you do, set the pointer to `nullptr` after deleting so a later accidental use fails loudly instead of silently corrupting memory.

## Thinking questions

- Why would you pass a pointer instead of a copy? Think about size, and about wanting to change the original.
- What is the difference between a pointer holding `nullptr` and a pointer that was never initialised?
- If `p` points to the first element of an array, what does `p + 2` mean, and why is it not just "address plus 2"?

## Practice

1. Create an `int`, a pointer to it, print the value three ways: directly, through the pointer, and by address. Change the value through the pointer.
2. Write a `swap` function using pointers that swaps two integers, and test it.
3. Create an array of 5 numbers, use a pointer to walk through it and print the sum, without using `[]` indexing in the loop.

## Task

Do [Task 8](../tasks/task8.md) - a pointer swap and array walk.
