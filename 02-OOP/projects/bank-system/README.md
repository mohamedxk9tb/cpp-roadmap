# Bank System

A small bank account system. It shows encapsulation and safe operations: the balance is private, every change goes through a checked function, and a failed operation changes nothing.

## What it does

- Creates accounts with an owner and a starting balance.
- Deposits money, refusing zero or negative amounts.
- Withdraws money, refusing amounts larger than the balance.
- Transfers money between accounts, reusing `withdraw` and `deposit` so a failed transfer leaves both accounts unchanged.

## Files

- `BankAccount.h` - the class declaration.
- `BankAccount.cpp` - the member function definitions.
- `main.cpp` - creates two accounts, deposits, tries a bad withdrawal, transfers money, and prints the final balances.

## Build and run

```bash
g++ -std=c++20 -Wall -Wextra -o /tmp/bank-system main.cpp BankAccount.cpp
/tmp/bank-system
```

Expected output:

```
Starting balances:
Layla: $1000
Omar: $500

After Layla deposits $250:
Layla: $1250
Withdraw failed: not enough money.

Transferred $300 from Layla to Omar.
Transfer failed: Omar does not have $2000.

Final balances:
Layla: $950
Omar: $800
```

## Ideas to extend it

- Add an account number and a list of accounts.
- Record each transaction in a history list.
- Add interest that is applied once a month.
- Add a savings account type that inherits from `BankAccount` and adds an interest rate.
