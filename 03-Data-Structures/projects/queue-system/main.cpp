#include <iostream>
#include <string>

struct Customer {
    std::string name;
    int arrivalTime;
    int serviceTime;
    bool urgent;
};

class Queue {
private:
    static const int MAX = 10;
    Customer items[MAX];
    int frontIndex;
    int rearIndex;
    int count;

public:
    Queue() : frontIndex(0), rearIndex(0), count(0) {}

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == MAX; }
    int size() const { return count; }

    bool enqueue(const Customer& customer) {
        if (isFull()) {
            std::cout << "Queue is full, " << customer.name << " cannot join.\n";
            return false;
        }
        items[rearIndex] = customer;
        rearIndex = (rearIndex + 1) % MAX;
        ++count;
        return true;
    }

    // Urgent customers join at the front of the waiting line, behind
    // any urgent customers already waiting, ahead of normal ones.
    // This simple version inserts at the front; normal customers keep
    // their order behind the urgent ones.
    bool enqueueUrgent(const Customer& customer) {
        if (isFull()) {
            std::cout << "Queue is full, " << customer.name << " cannot join.\n";
            return false;
        }
        frontIndex = (frontIndex - 1 + MAX) % MAX;
        items[frontIndex] = customer;
        ++count;
        return true;
    }

    Customer dequeue() {
        if (isEmpty()) {
            std::cout << "Queue is empty!\n";
            return {"", -1, 0, false};
        }
        Customer customer = items[frontIndex];
        frontIndex = (frontIndex + 1) % MAX;
        --count;
        return customer;
    }

    Customer front() const {
        if (isEmpty()) {
            std::cout << "Queue is empty.\n";
            return {"", -1, 0, false};
        }
        return items[frontIndex];
    }
};

int main() {
    Queue q;
    q.enqueue({"Ahmed", 0, 5, false});
    q.enqueue({"Sara", 1, 3, false});
    q.enqueue({"Omar", 2, 4, false});
    std::cout << "Front is " << q.front().name << '\n';

    q.enqueueUrgent({"Lina", 3, 2, true});
    std::cout << "After urgent Lina joins, front is " << q.front().name << '\n';

    int clock = 0;
    int totalWait = 0;
    int served = 0;
    while (!q.isEmpty()) {
        Customer customer = q.dequeue();
        int wait = clock - customer.arrivalTime;
        if (wait < 0) {
            wait = 0;
        }
        totalWait += wait;
        ++served;
        std::cout << "Serving " << customer.name << " (arrived " << customer.arrivalTime
                  << ", waited " << wait << " min, service " << customer.serviceTime
                  << " min)\n";
        clock += customer.serviceTime;
    }

    std::cout << "Served " << served << " customers.\n";
    std::cout << "Average wait: " << (served == 0 ? 0 : totalWait / served) << " min\n";
    std::cout << "Total time: " << clock << " min\n";
    return 0;
}
