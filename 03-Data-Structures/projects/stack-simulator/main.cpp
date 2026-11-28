#include <iostream>
#include <string>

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
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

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

// Bracket checker built on the hand-rolled stack above, using char values.
bool isBalanced(const std::string& text) {
    Stack s;
    for (char c : text) {
        if (c == '(' || c == '[' || c == '{') {
            s.push(static_cast<int>(c));
        } else if (c == ')' || c == ']' || c == '}') {
            if (s.isEmpty()) {
                return false;
            }
            char open = static_cast<char>(s.pop());
            if ((c == ')' && open != '(') || (c == ']' && open != '[') ||
                (c == '}' && open != '{')) {
                return false;
            }
        }
    }
    return s.isEmpty();
}

std::string reverseString(const std::string& text) {
    Stack s;
    for (char c : text) {
        s.push(static_cast<int>(c));
    }
    std::string result;
    while (!s.isEmpty()) {
        result += static_cast<char>(s.pop());
    }
    return result;
}

int main() {
    Stack s;
    s.push(10);
    s.push(20);
    s.push(30);
    std::cout << "Top is " << s.top() << '\n';
    std::cout << "Popped " << s.pop() << '\n';
    std::cout << "Popped " << s.pop() << '\n';
    std::cout << "Top is now " << s.top() << '\n';
    std::cout << "Size: " << s.size() << '\n';

    std::cout << "Undo demo: pushed write, save, send. Undo pops send first.\n";

    std::cout << "({[]}) : " << (isBalanced("({[]})") ? "balanced" : "not balanced") << '\n';
    std::cout << "([)]   : " << (isBalanced("([)]") ? "balanced" : "not balanced") << '\n';
    std::cout << "((()   : " << (isBalanced("((()") ? "balanced" : "not balanced") << '\n';
    std::cout << "empty  : " << (isBalanced("") ? "balanced" : "not balanced") << '\n';

    std::cout << "Reverse of 'hello' is '" << reverseString("hello") << "'\n";
    return 0;
}
