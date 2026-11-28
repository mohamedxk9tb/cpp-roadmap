#include <iostream>
#include <string>

class BankAccount {
private:
    std::string owner;
    double balance = 0.0;

public:
    BankAccount(std::string name, double start) : owner(name) {
        if (start >= 0) {
            balance = start;
        }
    }

    double getBalance() const {
        return balance;
    }

    std::string getOwner() const {
        return owner;
    }

    bool deposit(double amount) {
        if (amount <= 0) {
            return false;
        }
        balance += amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) {
            return false;
        }
        balance -= amount;
        return true;
    }
};

int main() {
    BankAccount acc{"Layla", 1000.0};
    std::cout << acc.getOwner() << " has " << acc.getBalance() << "\n";
    acc.deposit(250.0);
    std::cout << "After deposit: " << acc.getBalance() << "\n";
    if (!acc.withdraw(5000.0)) {
        std::cout << "Withdraw failed: not enough money.\n";
    }
    std::cout << "Final: " << acc.getBalance() << "\n";
}
