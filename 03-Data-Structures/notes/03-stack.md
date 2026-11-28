# 03 - Stacks

## The hook

A stack of plates in a cafeteria. You put a clean plate on top. When someone needs a plate, they take the top one. Nobody reaches into the middle and pulls out plate number three. That would be chaos, and also a broken plate.

A stack is last in, first out. LIFO. The last thing you pushed is the first thing you pop. Only the top is ever touched.

![Stack](../../assets/ds/stack.gif)

## How it actually works

A stack has three main operations. `push` puts a value on top. `pop` removes the top value. `peek` or `top` looks at it without removing it. That is the whole interface, and that strictness is the feature. Because you can only touch the top, a stack is perfect for anything that needs to undo in reverse order.

Think about undo in a text editor. You type A, then B, then C. Undo removes C first, then B, then A. That is a stack. Function calls work the same way. When `main` calls `foo` and `foo` calls `bar`, `bar` has to finish before `foo` can, and `foo` before `main`. Your program keeps a call stack for exactly this.

Bracket matching is the classic stack exercise, and it is genuinely useful. Walk through a string, push every opening bracket, and every time you see a closing bracket, pop and check it matches. If the stack is empty at the end, the brackets balance. If you ever pop the wrong kind, they do not.

## Code walkthrough

```cpp
#include <iostream>
#include <string>

class Stack {
private:
    static const int MAX = 100;
    int items[MAX];
    int topIndex;

public:
    Stack() : topIndex(-1) {}

    bool isEmpty() const { return topIndex == -1; }
    bool isFull() const { return topIndex == MAX - 1; }

    void push(int value) {
        if (isFull()) {
            std::cout << "Stack overflow, cannot push " << value << '\n';
            return;
        }
        items[++topIndex] = value;
    }

    int pop() {
        if (isEmpty()) {
            std::cout << "Stack underflow!\n";
            return -1;
        }
        return items[topIndex--];
    }

    int top() const {
        if (isEmpty()) {
            std::cout << "Stack is empty.\n";
            return -1;
        }
        return items[topIndex];
    }
};

int main() {
    Stack s;
    s.push(10);
    s.push(20);
    s.push(30);
    std::cout << "Top is " << s.top() << '\n';
    std::cout << "Popped " << s.pop() << '\n';
    std::cout << "Top is now " << s.top() << '\n';
    return 0;
}
```

Line by line: the stack stores values in a fixed array and tracks the top with `topIndex`, starting at -1 to mean empty. `push` checks for overflow first, then moves the index up and stores the value. `pop` checks for underflow, then returns the top value and moves the index down. `top` just peeks without moving anything. In `main` we push 10, 20, 30, so 30 is on top. Popping it leaves 20 on top.

Expected output:

```text
Top is 30
Popped 30
Top is now 20
```

```mermaid
flowchart TD
    A["push 10"] --> B["push 20"]
    B --> C["push 30"]
    C --> D["pop -> 30"]
    D --> E["top is 20"]
```

## Common mistakes

Popping an empty stack is the one that bites everyone. Always check `isEmpty` before you pop or peek. My first bracket checker crashed on the input `)` because I popped from an empty stack on the very first character.

Mixing up the order of `++topIndex` and the assignment is another. `items[++topIndex] = value` moves first, then stores. `items[topIndex++] = value` stores first, then moves. With `topIndex` starting at -1, only the first one is right. Get this wrong and your first push writes to index -1, which is a crash or silent corruption.

And do not use a stack when you need random access. If you keep popping everything just to look at the bottom, you picked the wrong structure.

## Practice

1. Write a bracket checker for `()`, `[]` and `{}` using a stack.
2. Reverse a string using a stack. Push every character, pop them all out.
3. Convert a decimal number to binary using a stack. Think about why the remainders come out backwards, and why a stack fixes that.

## Task

Do [Task 3 - Stack simulator](../tasks/task3.md). You will build undo, bracket checking and a small expression helper.
