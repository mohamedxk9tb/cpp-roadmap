# 05 - Abstraction

## A real-life hook

You drive a car with a steering wheel, pedals, and a gear stick. You do not think about fuel injection timing or the gearbox internals. The car hides the complex parts and shows you a simple interface. That hiding is abstraction.

In code, abstraction means showing what an object does and hiding how it does it.

## The idea in one paragraph

An abstract class is a class with at least one pure virtual function, written `= 0`. You cannot create an object of an abstract class directly. Derived classes must implement the pure virtual functions, or they stay abstract too. The base class defines the contract: every drawable thing can draw, every payable thing can pay. How each one does it is its own business.

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Drawable {
public:
    virtual ~Drawable() = default;
    virtual void draw() const = 0;
    virtual std::string label() const = 0;
};

class TextBox : public Drawable {
private:
    std::string text;

public:
    explicit TextBox(std::string t) : text(t) {}

    void draw() const override {
        std::cout << "[ " << text << " ]\n";
    }

    std::string label() const override {
        return "TextBox";
    }
};

class Button : public Drawable {
private:
    std::string caption;

public:
    explicit Button(std::string c) : caption(c) {}

    void draw() const override {
        std::cout << "< " << caption << " >\n";
    }

    std::string label() const override {
        return "Button";
    }
};

int main() {
    std::vector<std::unique_ptr<Drawable>> screen;
    screen.push_back(std::make_unique<TextBox>("Hello"));
    screen.push_back(std::make_unique<Button>("Save"));
    screen.push_back(std::make_unique<Button>("Cancel"));

    for (const auto& item : screen) {
        std::cout << item->label() << ": ";
        item->draw();
    }

    // Drawable d;  // This line would not compile. Drawable is abstract.
}
```

Expected output:

```
TextBox: [ Hello ]
Button: < Save >
Button: < Cancel >
```

### Walkthrough, line by line

- `virtual void draw() const = 0;` is a pure virtual function. The `= 0` means "no implementation here, a derived class must provide one".
- `Drawable` is now abstract. The commented-out line at the bottom would fail to compile, and that failure is a feature. It stops anyone from creating a vague, half-finished drawable.
- `TextBox` and `Button` each implement `draw` and `label` in their own way. The main loop never needs to know which is which.
- The vector holds `unique_ptr<Drawable>`, so the screen can mix any drawable type. Adding a new widget later means writing one new class, not editing the loop.
- `virtual ~Drawable() = default;` is there again for the same reason as in note 04: deleting through a base pointer must run the right destructor.

When should you use an abstract class instead of a normal base class? Use one when the base idea makes no sense on its own. A generic Shape has no area. A generic Drawable has nothing to draw. If the base can stand alone with a sensible default, a plain virtual function is enough.

## A picture of it

```mermaid
classDiagram
    Drawable <|-- TextBox
    Drawable <|-- Button
    class Drawable {
        <<abstract>>
        +draw()*
        +label()*
    }
    class TextBox {
        -string text
        +draw()
    }
    class Button {
        -string caption
        +draw()
    }
```

The star marks the pure virtual functions. Every child must fill them in.

## Common mistakes

1. **Trying to create an abstract object.** The compiler error says the class is abstract. Read which function is still pure, and implement it.
2. **Forgetting one pure virtual function in a derived class.** That derived class silently stays abstract, and the error only shows up when you try to create it.
3. **Making everything abstract.** Not every base needs to be abstract. If the base has a sensible default behaviour, keep it concrete.
4. **Mixing up abstraction and encapsulation.** Encapsulation hides data. Abstraction hides complexity behind an interface. They work together, but they are not the same word.

## Practice

1. Add an `Image` class to the example with a file name, and add it to the screen.
2. Write an abstract `PaymentMethod` with a pure virtual `pay(double amount)`. Add `Cash` and `Card` classes.
3. What happens if you remove `= 0` from `draw` but keep it virtual? Is `Drawable` still abstract?

## Try it yourself

Work through [Task 5](../tasks/task5-abstraction.md).
