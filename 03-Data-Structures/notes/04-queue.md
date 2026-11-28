# 04 - Queues

## The hook

A queue at a bakery. The first person in line gets served first. A new person joins at the back. Nobody jumps the line, unless they enjoy getting shouted at. That is a queue, and honestly it is the fairest structure in this whole section.

A queue is first in, first out. FIFO. You add at the back, called enqueue, and you remove from the front, called dequeue. The person who waited longest leaves first.

![Queue](../../assets/ds/queue.gif)

## How it actually works

A queue needs two ends. `front` is where items leave, `rear` is where items arrive. In the simplest array version, both indices move forward as you use the queue, which wastes the space at the front. The fix is a circular queue: when `rear` reaches the end of the array, it wraps back to index 0 if there is free space there. That one trick makes a fixed-size queue actually usable.

Queues show up everywhere once you start looking. Printers use a queue, because print jobs should finish in the order they arrived. Operating systems schedule processes in queues. Breadth-first search, which you will meet in algorithms, explores a graph level by level using a queue. And any time a program handles requests faster than it can process them, a queue sits in the middle holding the waiting work.

So when do you pick a queue over a stack? Ask yourself one question. Does the thing that arrived first need to leave first? If yes, queue. If the most recent thing needs to leave first, stack. That single question decides it most of the time.

## Code walkthrough

```cpp
#include <iostream>

class Queue {
private:
    static const int MAX = 5;
    int items[MAX];
    int frontIndex;
    int rearIndex;
    int count;

public:
    Queue() : frontIndex(0), rearIndex(0), count(0) {}

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == MAX; }

    void enqueue(int value) {
        if (isFull()) {
            std::cout << "Queue is full, cannot add " << value << '\n';
            return;
        }
        items[rearIndex] = value;
        rearIndex = (rearIndex + 1) % MAX;
        ++count;
    }

    int dequeue() {
        if (isEmpty()) {
            std::cout << "Queue is empty!\n";
            return -1;
        }
        int value = items[frontIndex];
        frontIndex = (frontIndex + 1) % MAX;
        --count;
        return value;
    }

    int front() const {
        if (isEmpty()) {
            std::cout << "Queue is empty.\n";
            return -1;
        }
        return items[frontIndex];
    }
};

int main() {
    Queue q;
    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    std::cout << "Front is " << q.front() << '\n';
    std::cout << "Served " << q.dequeue() << '\n';
    std::cout << "Front is now " << q.front() << '\n';
    return 0;
}
```

Line by line: we keep `frontIndex`, `rearIndex` and a `count` so we can tell full from empty without confusion. `enqueue` stores at `rearIndex`, then moves it forward with `% MAX`, which is the wrap-around trick. `dequeue` reads from `frontIndex`, moves it forward the same way, and drops the count. In `main`, 10 arrives first, so 10 is served first, and 20 becomes the new front.

Expected output:

```text
Front is 10
Served 10
Front is now 20
```

```mermaid
flowchart LR
    A["enqueue 10"] --> B["enqueue 20"]
    B --> C["enqueue 30"]
    C --> D["dequeue -> 10"]
    D --> E["front is 20"]
```

## Common mistakes

The full-versus-empty confusion is the famous one. In a plain circular queue, `front == rear` can mean either empty or full. That is why this version keeps a separate `count`. I skipped the count once, used a flag instead, forgot to update the flag in one place, and spent a whole evening wondering why my queue reported full after three items.

Forgetting the modulo is another. Without `% MAX`, the rear index walks off the end of the array and you get a crash or garbage. The modulo is not decoration, it is the whole circular idea.

And dequeuing from an empty queue is just as bad as popping an empty stack. Check first.

## Practice

1. Simulate a printer queue. Add five jobs, print them in order, and report how long each one waited.
2. Implement a queue using two stacks. It sounds weird, and it works, and figuring out why is a great thinking exercise.
3. Write a circular queue from scratch and test the wrap-around by filling it, emptying half of it, then filling it again.

## Task

Do [Task 4 - Queue system](../tasks/task4.md). You will build a queue with priorities and waiting times.
