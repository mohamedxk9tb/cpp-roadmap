#include <iostream>

#include "BankAccount.h"

int main() {
    BankAccount layla{"Layla", 1000.0};
    BankAccount omar{"Omar", 500.0};

    std::cout << "Starting balances:\n";
    layla.print();
    omar.print();

    layla.deposit(250.0);
    std::cout << "\nAfter Layla deposits $250:\n";
    layla.print();

    if (!layla.withdraw(5000.0)) {
        std::cout << "Withdraw failed: not enough money.\n";
    }

    if (layla.transferTo(omar, 300.0)) {
        std::cout << "\nTransferred $300 from Layla to Omar.\n";
    }

    if (!omar.transferTo(layla, 2000.0)) {
        std::cout << "Transfer failed: Omar does not have $2000.\n";
    }

    std::cout << "\nFinal balances:\n";
    layla.print();
    omar.print();
    return 0;
}
