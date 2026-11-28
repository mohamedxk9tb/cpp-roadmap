#pragma once

#include <string>

class BankAccount {
private:
    std::string owner;
    double balance = 0.0;

public:
    BankAccount(std::string owner, double startBalance);

    std::string getOwner() const;
    double getBalance() const;

    bool deposit(double amount);
    bool withdraw(double amount);
    bool transferTo(BankAccount& other, double amount);
    void print() const;
};
