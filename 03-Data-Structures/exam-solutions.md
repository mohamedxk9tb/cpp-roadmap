# Exam Solutions - 03 Data Structures

Total: 100 marks. Work through the exam first, then check here.

## Part A - MCQs (30 marks)

1. **b) O(1)** - Array access is a calculation, not a search. Start address plus index times element size.
2. **b) Inserting a node right after that node** - You just rewire two pointers. Finding the 100th node still costs O(n) walking.
3. **b) Last in, first out** - Like a stack of plates.
4. **b) Queue** - First in, first out. The printer serves the job that arrived first.
5. **c) Push and pop at both ends** - That is what double-ended means.
6. **c) `std::unordered_map`** - Average O(1) lookup by key, and you said order does not matter.
7. **c) Sorted order** - Left, node, right on a BST visits values from smallest to largest.
8. **b) A collision** - Two keys, same bucket. Handled by chaining or probing.
9. **b) Entries divided by buckets** - 8 entries over 10 buckets is 0.8.
10. **c) O(n)** - Sorted input makes a plain BST into a straight line. Each new node goes to the far right.

## Part B - Short Answer (30 marks)

**1.** Inserting in the middle of an array means every element after the gap has to shift one place to the right to make room. If there are n elements after it, that is n moves, so O(n). Think of a full row of lockers: to squeeze a new locker in the middle, you have to move every locker after it. In a linked list, inserting after a known node only rewires two pointers: the new node points at the next node, and the current node points at the new node. No other node moves. Think of a treasure hunt: you just change one clue to point at the new clue, and the new clue points at the old next clue. Nothing else changes. (6)

**2.** Undo is a stack. The last action you did is the first one you undo, which is exactly LIFO. A queue would undo your oldest action first, which is backwards. You typed a sentence, then deleted a word, then typed another word. Undo should remove that last word first. With a queue, undo would remove the sentence you typed first, which is not what any user expects, and redo becomes a mess too. (6)

**3.** `std::map` keeps keys sorted in a balanced tree. Lookup and insert are O(log n), and you can walk the keys in order or find a range. `std::unordered_map` uses a hash table. Average lookup and insert are O(1), but the keys come out in no particular order. Pick map when you need sorted output, a leaderboard printed in order, or the smallest key above a value. Pick unordered_map when you only need fast lookup by exact key, like counting word frequencies or caching a user by ID, and order does not matter. (6)

**4.** Load factor is 8 / 10 = 0.8. As it rises, buckets hold more entries, collisions get more common, and each lookup scans a longer chain, so average lookup drifts away from O(1) towards O(n). Rehashing fixes it by allocating a bigger table, usually about twice the size, and rehashing every key into the new buckets. That one operation is expensive, but it spreads the entries out again and restores fast lookups. (6)

**5.** No, it is not good advice. A linked list searches in O(n), because you walk node by node until you find the ID. With a million records, a search could scan a million nodes. Fast inserts do not help if your program spends all day searching. Use a hash table (`std::unordered_map`) for O(1) average lookup by ID, or a balanced tree (`std::map`) for O(log n) lookup if you also need the IDs in order. (6)

## Part C - Coding (40 marks)

### Task 1 - Stack from scratch (12 marks)

```cpp
#include <iostream>

class Stack {
private:
    int* items;
    int capacity;
    int topIndex;

    void grow() {
        int newCapacity = capacity * 2;
        int* newItems = new int[newCapacity];
        for (int i = 0; i <= topIndex; ++i) {
            newItems[i] = items[i];
        }
        delete[] items;
        items = newItems;
        capacity = newCapacity;
    }

public:
    Stack() : items(new int[4]), capacity(4), topIndex(-1) {}

    ~Stack() { delete[] items; }

    bool isEmpty() const { return topIndex == -1; }
    int size() const { return topIndex + 1; }

    void push(int value) {
        if (topIndex + 1 == capacity) {
            grow();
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
    s.push(1);
    s.push(2);
    s.push(3);
    std::cout << "Top is " << s.top() << '\n';
    while (!s.isEmpty()) {
        std::cout << "Popped " << s.pop() << '\n';
    }
    return 0;
}
```

Expected output:

```text
Top is 3
Popped 3
Popped 2
Popped 1
```

Marks: push/pop/top/isEmpty/size working (6), dynamic growth (2), underflow handled (2), main demo (2).

### Task 2 - Reverse a linked list (13 marks)

```cpp
#include <iostream>

struct Node {
    int data;
    Node* next;
    Node(int value) : data(value), next(nullptr) {}
};

Node* reverseList(Node* head) {
    Node* prev = nullptr;
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;  // save it before we overwrite it
        current->next = prev;            // flip the arrow
        prev = current;                  // move prev forward
        current = nextNode;              // move current forward
    }
    return prev;
}

void printList(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        std::cout << current->data;
        if (current->next != nullptr) {
            std::cout << " -> ";
        }
        current = current->next;
    }
    std::cout << '\n';
}

int main() {
    Node* head = new Node(1);
    head->next = new Node(2);
    head->next->next = new Node(3);
    head->next->next->next = new Node(4);

    head = reverseList(head);
    printList(head);  // 4 -> 3 -> 2 -> 1

    Node* current = head;
    while (current != nullptr) {
        Node* toDelete = current;
        current = current->next;
        delete toDelete;
    }
    return 0;
}
```

Expected output:

```text
4 -> 3 -> 2 -> 1
```

Marks: correct three-pointer reversal (7), O(1) extra space (2), main builds and prints (2), memory freed (2).

### Task 3 - Bracket checker (15 marks)

```cpp
#include <iostream>
#include <stack>
#include <string>

// A stack is the right structure here because brackets close in the
// reverse order they opened. The most recent opening bracket must be
// the first one closed, which is exactly last in, first out.
bool isBalanced(const std::string& text) {
    std::stack<char> s;
    for (char c : text) {
        if (c == '(' || c == '[' || c == '{') {
            s.push(c);
        } else if (c == ')' || c == ']' || c == '}') {
            if (s.empty()) {
                return false;
            }
            char open = s.top();
            s.pop();
            if ((c == ')' && open != '(') ||
                (c == ']' && open != '[') ||
                (c == '}' && open != '{')) {
                return false;
            }
        }
    }
    return s.empty();
}

int main() {
    std::cout << "({[]}) : " << (isBalanced("({[]})") ? "balanced" : "not balanced") << '\n';
    std::cout << "([)]   : " << (isBalanced("([)]") ? "balanced" : "not balanced") << '\n';
    std::cout << "empty  : " << (isBalanced("") ? "balanced" : "not balanced") << '\n';
    return 0;
}
```

Expected output:

```text
({[]}) : balanced
([)]   : not balanced
empty  : balanced
```

Marks: correct matching logic (7), empty-stack check before popping (3), all three test cases pass (3), comment explaining why a stack fits (2).
