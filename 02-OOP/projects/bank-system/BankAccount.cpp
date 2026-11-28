#include "BankAccount.h"

#include <iostream>
#include <utility>

BankAccount::BankAccount(std::string owner, double startBalance)
    : owner(std::move(owner)) {
    if (startBalance >= 0.0) {
        balance = startBalance;
    }
}

std::string BankAccount::getOwner() const {
    return owner;
}

double BankAccount::getBalance() const {
    return balance;
}

bool BankAccount::deposit(double amount) {
    if (amount <= 0.0) {
        return false;
    }
    balance += amount;
    return true;
}

bool BankAccount::withdraw(double amount) {
    if (amount <= 0.0 || amount > balance) {
        return false;
    }
    balance -= amount;
    return true;
}

bool BankAccount::transferTo(BankAccount& other, double amount) {
    if (!withdraw(amount)) {
        return false;
    }
    other.deposit(amount);
    return true;
}

void BankAccount::print() const {
    std::cout << owner << ": $" << balance << "\n";
}
