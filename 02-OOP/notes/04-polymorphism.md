# 04 - Polymorphism

## A real-life hook

Press play on a playlist. A song plays, a podcast plays, a lecture plays. The button is the same. The behaviour is different for each item. That is polymorphism: one interface, many behaviours.

In C++, it means calling a function through a base-class pointer and getting the derived class version, not the base version.

![Polymorphism diagram](../../assets/oop/polymorphism.gif)

## The idea in one paragraph

A `virtual` function can be overridden in a derived class. When you call it through a base pointer or reference, C++ looks at the real object type at runtime and picks the right version. That lookup is called dynamic dispatch. Without `virtual`, the call is decided at compile time from the pointer type, and you get the base version even when the object is derived. That surprise cost me a full debugging evening once.

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Shape {
public:
    virtual ~Shape() = default;

    virtual std::string name() const {
        return "Shape";
    }

    virtual double area() const {
        return 0.0;
    }
};

class Circle : public Shape {
private:
    double radius;

public:
    explicit Circle(double r) : radius(r) {}

    std::string name() const override {
        return "Circle";
    }

    double area() const override {
        return 3.14159 * radius * radius;
    }
};

class Rectangle : public Shape {
private:
    double width;
    double height;

public:
    Rectangle(double w, double h) : width(w), height(h) {}

    std::string name() const override {
        return "Rectangle";
    }

    double area() const override {
        return width * height;
    }
};

void printArea(const Shape& shape) {
    std::cout << shape.name() << " area: " << shape.area() << "\n";
}

int main() {
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(3.0));
    shapes.push_back(std::make_unique<Rectangle>(4.0, 5.0));
    shapes.push_back(std::make_unique<Circle>(1.0));

    for (const auto& shape : shapes) {
        printArea(*shape);
    }
}
```

Expected output:

```
Circle area: 28.2743
Rectangle area: 20
Circle area: 3.14159
```

### Walkthrough, line by line

- `virtual double area() const` in the base says: derived classes may replace this, and calls through a base reference should pick the replacement.
- `virtual ~Shape() = default;` is a virtual destructor. If you delete a derived object through a base pointer without it, the derived destructor never runs. That is a leak waiting to happen. Always add it when a class has any virtual function.
- `std::string name() const override` uses `override` on purpose. If you misspell the function or get the signature wrong, `override` makes the compiler tell you instead of silently creating a new unrelated function.
- `printArea(const Shape& shape)` takes a reference, not a copy. If it took a `Shape` by value, the derived part would be sliced off. Object slicing is a classic bug: you pass a Circle, it arrives as a plain Shape.
- `std::vector<std::unique_ptr<Shape>>` holds different shapes in one list. That is the payoff. One loop, many behaviours, and no `if` checking the type.
- `std::make_unique<Circle>(3.0)` creates the object safely. We cover smart pointers properly in note 10.

## A picture of it

```mermaid
classDiagram
    Shape <|-- Circle
    Shape <|-- Rectangle
    class Shape {
        <<abstract>>
        +area() double
        +name() string
    }
    class Circle {
        -double radius
        +area() double
    }
    class Rectangle {
        -double width
        -double height
        +area() double
    }
```

One `Shape*` can point at a Circle or a Rectangle. The call `shape->area()` picks the version that matches the real object.

## Common mistakes

1. **Forgetting `virtual` in the base.** The code compiles, the program runs, and every shape reports area 0. That silent wrong answer is worse than a crash.
2. **Forgetting the virtual destructor.** Same trap, but with leaked memory instead of wrong output.
3. **Passing objects by value and slicing them.** Use a pointer or reference when you want polymorphic behaviour.
4. **Overriding with a different signature.** A missing `const`, a different parameter type, and you have two functions instead of one override. The `override` keyword catches this.
5. **Calling a virtual function in a constructor.** During base construction, the object is still a base object. The derived override will not run yet.

## Practice

1. Add a `Triangle` class with base and height, and add it to the vector in `main`.
2. Remove `virtual` from `area` and run the program. What changes, and why?
3. Change `printArea` to take a `Shape` by value. What happens to the output?

## Try it yourself

Work through [Task 4](../tasks/task4-polymorphism.md).
