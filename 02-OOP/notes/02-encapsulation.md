# 02 - Encapsulation

## A real-life hook

An ATM lets you withdraw money, check your balance, and deposit cash. It does not let you reach inside and change the balance number directly. That is encapsulation. The machine hides its internal state and only offers safe buttons.

A class should work the same way. Hide the data, show the safe operations.

## The idea in one paragraph

Encapsulation means bundling data with the functions that use it, and controlling access to that data. `private` members can only be touched from inside the class. `public` functions are the buttons on the outside. Getters read a value. Setters change it, but only after checking it first.

```cpp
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
```

Expected output:

```
Layla has 1000
After deposit: 1250
Withdraw failed: not enough money.
Final: 1250
```

### Walkthrough, line by line

- `private:` hides `owner` and `balance`. Code in `main` cannot write `acc.balance = 999999;`. Try it. The compiler will stop you, and that is the point.
- The constructor takes a name and a starting balance, and it rejects a negative start. Bad data never gets in.
- `double getBalance() const` is a getter. The `const` at the end promises it will not change the object. Getters should almost always be `const`.
- `deposit` returns `false` for zero or negative amounts. Returning a bool is better than silently ignoring bad input, because the caller can react.
- `withdraw` checks two things: the amount is positive, and it is not more than the balance. One check is not enough. I once wrote only the second check and let a negative withdrawal add money. Yes, really.
- In `main`, every change goes through a function. The balance is never touched directly, so it can never become inconsistent.

## A picture of it

```mermaid
classDiagram
    class BankAccount {
        -string owner
        -double balance
        +BankAccount(name, start)
        +getBalance() double
        +getOwner() string
        +deposit(amount) bool
        +withdraw(amount) bool
    }
```

Minus means private, plus means public. The wall between them is the whole lesson.

## Common mistakes

1. **Making everything public again.** If all members are public, you have a struct with extra steps. Encapsulation only works when the data is actually hidden.
2. **A setter with no check.** A setter that accepts any value is just a public member wearing a costume.
3. **Forgetting `const` on getters.** Then you cannot call the getter on a `const` object, and the compiler error will confuse you for twenty minutes.
4. **Getters and setters for every single field, blindly.** Ask first: does outside code really need to change this? If not, give it a getter only, or no getter at all.

## Practice

1. Add a `setOwner` that refuses an empty name.
2. Add a `transferTo` function that moves money between two accounts. Where does the check belong?
3. Make a `Student` class with a private GPA and a setter that only accepts 0.0 to 4.0.

## Try it yourself

Work through [Task 2](../tasks/task2-encapsulation.md).
