# 02 - Linked Lists

## The hook

Imagine a treasure hunt. Each clue is hidden in a different room, and every clue tells you where the next one is. You cannot jump to clue number 5. You have to follow the chain from clue 1. That is a linked list.

A linked list is a chain of nodes. Each node holds some data and a pointer to the next node. The nodes can live anywhere in memory. They do not have to sit next to each other like an array. That freedom is the whole point, and also the whole headache.

![Linked list](../../assets/ds/linked-list.gif)

## How it actually works

A node looks like this: a value, plus a `next` pointer. The list keeps a pointer to the first node, called `head`. The last node points to `nullptr`, which is how you know the chain ends.

Inserting in the middle is cheap once you are there. You just rewire two pointers. No shifting. Deleting is the same story. The price you pay is access. To reach node number 100, you walk 100 steps from the head. There is no jumping straight to it, because the nodes are scattered.

So here is the trade-off, plain and simple. Arrays give you fast random access and slow inserts in the middle. Linked lists give you fast inserts and slow random access. Which one wins depends on what your program does most.

I remember the first time I drew this on paper and it finally clicked. I had been trying to memorise the pointer rewiring, and it kept slipping. Then I drew boxes and arrows, physically, with a pen, and the insert code wrote itself. Draw it. Seriously, draw it before you code it.

## Code walkthrough

```cpp
#include <iostream>

struct Node {
    int data;
    Node* next;
    Node(int value) : data(value), next(nullptr) {}
};

void printList(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        std::cout << current->data << " -> ";
        current = current->next;
    }
    std::cout << "nullptr\n";
}

int main() {
    Node* head = new Node(10);
    head->next = new Node(20);
    head->next->next = new Node(30);

    printList(head);  // 10 -> 20 -> 30 -> nullptr

    // Insert 15 after the first node.
    Node* extra = new Node(15);
    extra->next = head->next;
    head->next = extra;

    printList(head);  // 10 -> 15 -> 20 -> 30 -> nullptr

    // Free the memory, node by node.
    Node* current = head;
    while (current != nullptr) {
        Node* toDelete = current;
        current = current->next;
        delete toDelete;
    }
    return 0;
}
```

Line by line: `Node` holds an `int` and a pointer to the next node, and its constructor sets `next` to `nullptr` so a fresh node never points at random memory. `printList` walks from `head` until it hits `nullptr`, printing each value with an arrow. In `main` we build three nodes with `new` and link them by hand. Then we insert 15: we point the new node at 20 first, then point 10 at the new node. Order matters here. If you do it the other way round, you lose the rest of the list. Finally we delete every node one by one, because every `new` needs a matching `delete`.

Expected output:

```text
10 -> 20 -> 30 -> nullptr
10 -> 15 -> 20 -> 30 -> nullptr
```

```mermaid
flowchart LR
    Head["head"] --> A["10 | next"]
    A --> B["20 | next"]
    B --> C["30 | nullptr"]
```

## Common mistakes

Losing the list is the classic. If you overwrite `head->next` before saving where it pointed, the rest of the chain is gone and you have a memory leak. Save the old pointer first, always.

Forgetting to delete is the slow killer. Your program looks fine, then it eats more and more memory the longer it runs. Every `new` needs a `delete`. No exceptions.

Dereferencing a null pointer crashes the program. Check `current != nullptr` before you touch `current->data`. I have crashed more programs this way than I care to admit, usually at 1am, usually right before a deadline.

## Practice

1. Write a function that counts the nodes in a list.
2. Write a function that searches for a value and returns true or false.
3. Reverse a linked list in place. This one is a famous interview question, and it is much easier on paper first.

## Task

Do [Task 2 - Linked list manager](../tasks/task2.md). You will build insert, delete, search and reverse in one small program.
