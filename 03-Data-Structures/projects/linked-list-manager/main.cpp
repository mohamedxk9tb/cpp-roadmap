#include <iostream>

struct Node {
    int data;
    Node* next;
    Node(int value) : data(value), next(nullptr) {}
};

class LinkedList {
private:
    Node* head;

public:
    LinkedList() : head(nullptr) {}

    ~LinkedList() { clear(); }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void clear() {
        Node* current = head;
        while (current != nullptr) {
            Node* toDelete = current;
            current = current->next;
            delete toDelete;
        }
        head = nullptr;
    }

    void insertHead(int value) {
        Node* node = new Node(value);
        node->next = head;
        head = node;
    }

    void insertTail(int value) {
        Node* node = new Node(value);
        if (head == nullptr) {
            head = node;
            return;
        }
        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = node;
    }

    bool insertAfter(int target, int value) {
        Node* current = head;
        while (current != nullptr && current->data != target) {
            current = current->next;
        }
        if (current == nullptr) {
            std::cout << "Value " << target << " not found, cannot insert after it.\n";
            return false;
        }
        Node* node = new Node(value);
        node->next = current->next;
        current->next = node;
        return true;
    }

    bool removeValue(int value) {
        if (head == nullptr) {
            return false;
        }
        if (head->data == value) {
            Node* toDelete = head;
            head = head->next;
            delete toDelete;
            return true;
        }
        Node* current = head;
        while (current->next != nullptr && current->next->data != value) {
            current = current->next;
        }
        if (current->next == nullptr) {
            return false;
        }
        Node* toDelete = current->next;
        current->next = toDelete->next;
        delete toDelete;
        return true;
    }

    bool search(int value) const {
        Node* current = head;
        while (current != nullptr) {
            if (current->data == value) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    int size() const {
        int count = 0;
        Node* current = head;
        while (current != nullptr) {
            ++count;
            current = current->next;
        }
        return count;
    }

    void reverse() {
        Node* prev = nullptr;
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            current->next = prev;
            prev = current;
            current = nextNode;
        }
        head = prev;
    }

    void print() const {
        Node* current = head;
        while (current != nullptr) {
            std::cout << current->data;
            if (current->next != nullptr) {
                std::cout << " -> ";
            }
            current = current->next;
        }
        std::cout << " -> nullptr\n";
    }
};

int main() {
    LinkedList list;
    list.insertTail(10);
    list.insertTail(20);
    list.insertTail(30);
    std::cout << "After tail inserts: ";
    list.print();

    list.insertHead(5);
    std::cout << "After insert head 5: ";
    list.print();

    list.insertAfter(20, 25);
    std::cout << "After insert 25 after 20: ";
    list.print();

    std::cout << "Search 25: " << (list.search(25) ? "found" : "not found") << '\n';
    std::cout << "Search 99: " << (list.search(99) ? "found" : "not found") << '\n';
    std::cout << "Size: " << list.size() << '\n';

    list.removeValue(20);
    std::cout << "After removing 20: ";
    list.print();

    list.reverse();
    std::cout << "After reverse: ";
    list.print();
    return 0;
}
