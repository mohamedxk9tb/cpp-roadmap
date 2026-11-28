# 12 - Templates Basics

## A real-life hook

You write a function that finds the biggest of two integers. Then you need the same thing for doubles. Then for strings. Three copies of the same logic, three chances to make a typo in one copy and not the others. Templates let you write the logic once and let the compiler generate the versions you need.

A template is a recipe for the compiler. It is not code that runs. It becomes code when you use it with a real type.

## The idea in one paragraph

A function template takes a type parameter, usually written `typename T` or `class T`. When you call it with an `int`, the compiler generates a version for `int`. Call it with a `std::string`, and it generates a version for that too. A class template works the same way for a whole class. The code must live in the header, because the compiler needs the full template definition at the point where it generates each version. That is the one practical rule that catches everyone the first time.

```cpp
#include <iostream>
#include <string>
#include <vector>

template <typename T>
T maxOf(T a, T b) {
    return (a > b) ? a : b;
}

template <typename T>
class SimpleVector {
private:
    std::vector<T> items;

public:
    void push(T value) {
        items.push_back(value);
    }

    T get(std::size_t index) const {
        return items.at(index);
    }

    std::size_t size() const {
        return items.size();
    }
};

int main() {
    std::cout << maxOf(3, 7) << "\n";
    std::cout << maxOf(2.5, 1.5) << "\n";
    std::cout << maxOf(std::string{"apple"}, std::string{"banana"}) << "\n";

    SimpleVector<int> numbers;
    numbers.push(10);
    numbers.push(20);
    std::cout << "numbers[1] = " << numbers.get(1) << "\n";

    SimpleVector<std::string> words;
    words.push("hello");
    words.push("world");
    std::cout << "words size: " << words.size() << "\n";
    std::cout << "words[0] = " << words.get(0) << "\n";
}
```

Expected output:

```
7
2.5
banana
numbers[1] = 20
words size: 2
words[0] = hello
```

### Walkthrough, line by line

- `template <typename T>` says: what follows works for any type `T`. `T` is a placeholder, not a real type.
- `T maxOf(T a, T b)` compares with `>`. That means `T` must support `>`. Call it with a type that does not, and the error will point inside the template. Those errors are famously long. Read the first line, not the whole wall.
- `maxOf(3, 7)` generates `maxOf<int>`. `maxOf(2.5, 1.5)` generates `maxOf<double>`. You do not write those versions. The compiler does.
- `maxOf(std::string{"apple"}, std::string{"banana"})` works because strings support `>`. It returns "banana" because "banana" sorts after "apple".
- `SimpleVector<int> numbers;` creates a whole class for `int`. `SimpleVector<std::string> words;` creates a separate class for strings. Same template, two generated classes.
- Inside the class, `std::vector<T> items;` does the real storage. Our class is a thin wrapper that shows the idea without reimplementing a vector from scratch.
- `items.at(index)` throws if the index is out of range, instead of reading garbage. That is a deliberate choice over `items[index]`.

Why templates instead of just using `auto` everywhere? `auto` deduces a type at one place. A template lets you write a reusable function or class that works for many types with one definition. The standard library is built on this: `std::vector`, `std::unique_ptr`, and `std::sort` are all templates.

## A picture of it

```mermaid
classDiagram
    class SimpleVector_T_ {
        -vector~T~ items
        +push(value)
        +get(index) T
        +size() int
    }
    class SimpleVector_int_ {
        -vector~int~ items
    }
    class SimpleVector_string_ {
        -vector~string~ items
    }
    SimpleVector_T_ --> SimpleVector_int_ : generates
    SimpleVector_T_ --> SimpleVector_string_ : generates
```

One template in, one real class out per type you use.

## Common mistakes

1. **Putting the template implementation in a .cpp file.** The compiler needs the definition where the template is used. Keep templates in headers. This is the number one template mistake.
2. **Assuming the template is checked when you write it.** It is mostly checked when you use it. A template that nobody instantiates can hide a bug for months.
3. **Calling a template with two different types.** `maxOf(3, 2.5)` fails, because `T` cannot be both `int` and `double`. Make both arguments the same type, or write the template with two type parameters.
4. **Over-templating everything.** Not every function needs a template. If you only ever call it with `int`, write it for `int`. Templates pay off when the same logic really is reused across types.
5. **Forgetting that templates bloat code.** Each type you use generates a separate copy. That is usually fine, but it is why a template used with twenty types is bigger than one used with two.

## Practice

1. Write a function template `swapValues` that swaps two values of any type.
2. Add a `pop` function to `SimpleVector` that removes and returns the last item. What should it do when the vector is empty?
3. Write a class template `Pair` with two members of possibly different types. Hint: that needs two type parameters, `typename T, typename U`.

## Try it yourself

Work through [Task 12](../tasks/task12-templates.md).
