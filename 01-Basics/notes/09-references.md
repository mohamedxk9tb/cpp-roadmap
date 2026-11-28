# 09 - References

## A real-life hook

A nickname. Your friend Mohamed is also "Kotb" to some people and "Mo" to others. Three names, one person. Change something about Mo and you changed Mohamed, because there was never a second person.

A reference is a nickname for a variable. It is another name for the same box in memory, not a copy and not an address you have to follow by hand. Pointers give you the address. References give you the thing itself under a new name.

![References vs pointers](../../assets/basics/references-vs-pointers.svg)

## The basic idea

```cpp
#include <iostream>

int main() {
    int score = 90;
    int& ref = score;

    std::cout << "score: " << score << "\n";
    std::cout << "ref: " << ref << "\n";

    ref = 95;
    std::cout << "score after changing ref: " << score << "\n";

    score = 100;
    std::cout << "ref after changing score: " << ref << "\n";
    return 0;
}
```

`int& ref = score;` says `ref` is another name for `score`. There is no separate box. Change one and the other changes, because they are the same storage. You must initialise a reference when you create it. A reference with nothing to refer to makes no sense, and the compiler will not allow it.

Expected output:

```text
score: 90
ref: 90
score after changing ref: 95
ref after changing score: 100
```

Read the first two lines again. Both print 90, because at that point nothing has changed yet. Then changing `ref` to 95 changes `score` too, and changing `score` to 100 changes `ref` too. One box, two names.

## References in functions, the main reason they exist

This is where references earn their keep. Passing by value copies. Passing by reference shares.

```cpp
#include <iostream>

void addBonus(int& score) {
    score += 5;
}

void printScore(const int& score) {
    std::cout << "Score: " << score << "\n";
}

int main() {
    int myScore = 80;
    addBonus(myScore);
    printScore(myScore);
    return 0;
}
```

`addBonus(myScore)` changes the real `myScore`, no `&` needed at the call site and no `*` inside the function. It reads like pass by value and behaves like sharing. That is why modern C++ prefers references for this job over raw pointers. `printScore` takes `const int&`, which means "share it so we avoid a copy, but do not let me change it". That pattern is everywhere in real code, especially with strings and other larger objects.

Expected output:

```text
Score: 85
```

## Swapping with references

Compare this with the pointer swap from note 08. Same result, far less punctuation.

```cpp
#include <iostream>

void swapValues(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

int main() {
    int x = 3;
    int y = 7;
    swapValues(x, y);
    std::cout << "x = " << x << ", y = " << y << "\n";
    return 0;
}
```

Expected output: `x = 7, y = 3`.

## References vs pointers

| Question | Reference | Pointer |
|----------|-----------|---------|
| Must it be initialised? | Yes, at creation | No, but should be |
| Can it be reseated to something else? | No, it sticks to the first variable | Yes, assign a new address |
| Can it be empty? | No | Yes, `nullptr` |
| Syntax in use | Same as a normal variable | Needs `*` to follow, `->` for members |
| Main use | Function parameters, aliases | Dynamic memory, optional targets, arrays |

A reference cannot be reseated. Once `ref` is `score`, writing `ref = other;` copies the value of `other` into `score`. It does not make `ref` point at `other`. That surprises people who expect pointer behaviour. It is not a bug. It is the design.

```mermaid
flowchart LR
    A["int score = 90"] --> B["int& ref = score"]
    B --> C["ref and score<br/>share one box"]
    D["int* ptr = &score"] --> E["ptr holds<br/>the address"]
    E --> F["*ptr follows<br/>the address"]
```

## Common mistakes

**Trying to create an empty reference.** `int& r;` does not compile. A reference needs a target from the start.

**Thinking assignment reseats a reference.** It copies the value. If you need reseating, you need a pointer.

**Returning a reference to a local variable.** The local dies when the function returns, and the reference dangles. Never return a reference to something created inside the function, unless it was passed in or lives longer than the call.

**Forgetting `const` on read-only parameters.** Without `const`, callers cannot pass temporary values, and readers of your code cannot tell that the function will not change the argument. Add `const` when you only read.

## Thinking questions

- If references are cleaner, why do pointers still exist? Think about "maybe there is nothing" and about changing what you point to.
- Why does `printScore` take `const int&` instead of plain `int`? Does it matter for an `int`? When does it matter a lot?
- What happens if you return a reference to a local variable and then use it? Try it in a test file and watch the warning.

## Practice

1. Write a function that increments a number by reference, and one that tries to do it by value. Compare the results.
2. Write `swapValues` for strings, then use it to swap two names.
3. Write a function that finds the largest element in an array and returns a reference to it, then change it through the reference.

## Task

Do [Task 9](../tasks/task9.md) - rewrite the pointer swap using references and compare both versions.
