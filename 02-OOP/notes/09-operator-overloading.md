# 09 - Operator Overloading

## A real-life hook

You can add two numbers with `+`. You can compare two strings with `==`. Would it not be nice to add two vectors the same way, or print a student with `cout << s` instead of writing five print lines every time?

Operator overloading lets a class define what an operator means for its own type. It makes user code read like normal code.

## The idea in one paragraph

You define a function named `operator+`, `operator==`, or `operator<<` and the compiler uses it when that operator appears with your type. Overload operators that make sense for the type, keep their usual meaning, and do not get clever. `+` should add, not subtract. `==` should compare, not print. A good rule: if a reader would be surprised by what the operator does, do not overload it that way.

```cpp
#include <iostream>

class Vector2D {
private:
    double x = 0.0;
    double y = 0.0;

public:
    Vector2D(double xValue, double yValue) : x(xValue), y(yValue) {}

    Vector2D operator+(const Vector2D& other) const {
        return Vector2D(x + other.x, y + other.y);
    }

    bool operator==(const Vector2D& other) const {
        return x == other.x && y == other.y;
    }

    friend std::ostream& operator<<(std::ostream& out, const Vector2D& v) {
        out << "(" << v.x << ", " << v.y << ")";
        return out;
    }
};

int main() {
    Vector2D a{1.0, 2.0};
    Vector2D b{3.0, 4.0};
    Vector2D c = a + b;
    std::cout << "a + b = " << c << "\n";
    std::cout << "a == b? " << (a == b ? "yes" : "no") << "\n";
    std::cout << "a == a? " << (a == a ? "yes" : "no") << "\n";
}
```

Expected output:

```
a + b = (4, 6)
a == b? no
a == a? yes
```

### Walkthrough, line by line

- `Vector2D operator+(const Vector2D& other) const` is a member function. `a + b` calls `a.operator+(b)`. It builds a new vector and returns it by value. It does not change `a` or `b`, which is why it is `const`.
- `operator==` compares both coordinates. It returns a bool, and it is also `const` because comparing should not change anything.
- `operator<<` is a `friend` function, not a member. It has to be, because the left side is `std::ostream`, not a `Vector2D`. A member version would force the awkward syntax `a << cout`, which nobody wants.
- `friend` gives that one function access to the private `x` and `y`. Friendship is narrow: only this function gets in, nothing else does.
- The function returns the stream by reference, so you can chain: `cout << a << b`. Returning `void` would break chaining.
- `a == b ? "yes" : "no"` needs the parentheses around the comparison. Without them, `<<` binds tighter than `==` in a surprising way, and the code will not do what you expect. I lost time to that exact mistake.

Which operators are usually members, and which are friends? `+`, `-`, `==`, and `<` are often members. `<<` and `>>` are almost always non-member friends. Assignment `=` and subscript `[]` must be members. That split is worth memorizing, because the compiler will enforce the last part.

## A picture of it

```mermaid
classDiagram
    class Vector2D {
        -double x
        -double y
        +operator+(other) Vector2D
        +operator==(other) bool
        +operator<<() ostream
    }
```

Think of each operator as a named function with a funny name. `a + b` is just a call in disguise.

## Common mistakes

1. **Overloading an operator to do something unrelated.** `+` that deletes a file is a joke that nobody will laugh at in a code review.
2. **Returning a reference to a local object.** `operator+` returns by value for a reason. Returning a reference to a local variable is a dangling reference.
3. **Forgetting `const` on comparison operators.** Then you cannot compare `const` objects, and the error points far from the cause.
4. **Overloading `<<` as a member.** It compiles in a weird way and the syntax comes out backwards. Use a friend function.
5. **Changing the operator's precedence or arity.** You cannot. `+` stays binary, `!` stays unary. The language decides that, not you.

## Practice

1. Add `operator-` to `Vector2D` and test it.
2. Add `operator!=` in terms of `operator==`. In C++20 you can also write `operator<=>`, but a simple `!=` is enough here.
3. Overload `<<` for the `Book` class from note 06, so `cout << book` prints title and author.

## Try it yourself

Work through [Task 9](../tasks/task9-operator-overloading.md).
