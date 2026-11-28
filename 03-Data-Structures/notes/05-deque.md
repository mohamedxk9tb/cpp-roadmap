# 05 - Deque

## The hook

A deque, pronounced "deck", is the structure that could not pick a side. A stack only touches the top. A queue touches the front and the back, but each end has one job. A deque lets you push and pop from both ends. Both ends are open for business.

Think about a deck of cards in your hands. You can draw from the top or the bottom, and you can add a card to either end. That flexibility is handy, but it also means you have to think harder about which end you mean.

## How it actually works

Deque stands for double-ended queue. It supports `push_front`, `push_back`, `pop_front`, `pop_back`, plus peeking at both ends. Everything is O(1) in the standard library version, `std::deque`, which stores its elements in chunks so it can grow at either end without shifting the whole thing.

When is a deque the right call? Sliding window problems are the classic. You keep a window of the last k elements, adding new ones at the back and dropping old ones from the front. Browser history is another loose example, moving forward and back. And any time you are not sure whether you need a stack or a queue yet, a deque lets you prototype with both ends open and tighten the rules later.

The price of that freedom is a bit more complexity inside, and slightly slower random access than a vector, because the elements are not all in one flat block. For most programs that difference is tiny. For a hot loop over millions of elements, it can matter, and that is where you measure instead of guessing.

## Code walkthrough

```cpp
#include <deque>
#include <iostream>

int main() {
    std::deque<int> d;

    d.push_back(10);
    d.push_back(20);
    d.push_front(5);

    std::cout << "Front: " << d.front() << '\n';  // 5
    std::cout << "Back: " << d.back() << '\n';    // 20

    d.pop_front();  // removes 5
    d.pop_back();   // removes 20

    std::cout << "Left with: ";
    for (int value : d) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
    return 0;
}
```

Line by line: we create an empty `std::deque<int>`. `push_back(10)` then `push_back(20)` gives us 10, 20. `push_front(5)` puts 5 before them, so the order is 5, 10, 20. `front()` reads 5 and `back()` reads 20 without removing anything. Then `pop_front` drops the 5 and `pop_back` drops the 20, leaving only 10, which the loop prints.

Expected output:

```text
Front: 5
Back: 20
Left with: 10
```

Here is the same idea with a hand-rolled circular array, so you can see the mechanics. The standard library version is better in real code, but building this once makes the idea stick.

```cpp
#include <iostream>

class Deque {
private:
    static const int MAX = 6;
    int items[MAX];
    int frontIndex;
    int rearIndex;
    int count;

public:
    Deque() : frontIndex(0), rearIndex(0), count(0) {}

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == MAX; }

    void pushBack(int value) {
        if (isFull()) { std::cout << "Deque is full.\n"; return; }
        items[rearIndex] = value;
        rearIndex = (rearIndex + 1) % MAX;
        ++count;
    }

    void pushFront(int value) {
        if (isFull()) { std::cout << "Deque is full.\n"; return; }
        frontIndex = (frontIndex - 1 + MAX) % MAX;
        items[frontIndex] = value;
        ++count;
    }

    int popFront() {
        if (isEmpty()) { std::cout << "Deque is empty.\n"; return -1; }
        int value = items[frontIndex];
        frontIndex = (frontIndex + 1) % MAX;
        --count;
        return value;
    }
};

int main() {
    Deque d;
    d.pushBack(10);
    d.pushFront(5);
    std::cout << "Popped from front: " << d.popFront() << '\n';
    return 0;
}
```

The trick to watch is `pushFront`. Moving the front index backwards needs `(frontIndex - 1 + MAX) % MAX`, because plain `-1 % MAX` in C++ can stay negative. I wrote it without the `+ MAX` once and got an index of -1. The program did not crash immediately, which made it worse, because it corrupted memory quietly.

Expected output:

```text
Popped from front: 5
```

```mermaid
flowchart LR
    L["pop_front / push_front"] --- A["5"]
    A --- B["10"]
    B --- C["20"]
    C --- R["pop_back / push_back"]
```

## Common mistakes

Mixing up the ends is the obvious one. `push_front` and `push_back` do opposite things, and when you are tired they start to blur. Print the deque after each operation while you are learning. It takes ten seconds and saves an hour.

Forgetting the `+ MAX` in the backwards modulo, as above, is the sneaky one. Always add MAX before taking the modulo when you move backwards.

And do not use a deque as a random-access array in a tight loop if a vector would do. A deque is for its ends. If you mostly index by position, use a vector.

## Practice

1. Use a deque to check if a string is a palindrome. Pop from both ends and compare.
2. Solve a sliding window maximum problem with a deque. Start small, with a window of 3.
3. Build a tiny undo and redo system. Undo pops from one end, redo pushes back. Where does a deque help, and where does it just add confusion?

## Task

Do [Task 5 - Deque playground](../tasks/task5.md). You will test both ends until the behaviour feels natural.
