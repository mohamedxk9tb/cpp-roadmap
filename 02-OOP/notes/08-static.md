# 08 - Static Members

## A real-life hook

A university keeps a count of how many students are enrolled. That number does not belong to any single student. It belongs to the university itself, or in code, to the class. Every student object can read it, but there is only one copy of it.

Static members are the class-level facts and functions: shared by all objects, owned by none of them.

## The idea in one paragraph

A static data member exists once per class, not once per object. All objects share it. A static member function can be called without an object, but it can only touch static members, because there is no single object for it to read from. A classic use is counting live objects, or holding a value that is the same for everyone, like a maximum class size.

```cpp
#include <iostream>
#include <string>

class Student {
private:
    std::string name;
    static int totalStudents;

public:
    explicit Student(std::string n) : name(n) {
        ++totalStudents;
    }

    ~Student() {
        --totalStudents;
    }

    static int getTotal() {
        return totalStudents;
    }

    void introduce() const {
        std::cout << name << " is one of "
                  << totalStudents << " students.\n";
    }
};

int Student::totalStudents = 0;

int main() {
    std::cout << "At start: " << Student::getTotal() << "\n";

    Student s1{"Sara"};
    Student s2{"Omar"};
    s1.introduce();
    s2.introduce();
    std::cout << "Total: " << Student::getTotal() << "\n";

    {
        Student s3{"Mona"};
        std::cout << "Inside block: " << Student::getTotal() << "\n";
    }
    std::cout << "After block: " << Student::getTotal() << "\n";
}
```

Expected output:

```
At start: 0
Sara is one of 2 students.
Omar is one of 2 students.
Inside block: 3
After block: 2
```

### Walkthrough, line by line

- `static int totalStudents;` inside the class only declares the member. It does not create storage for it.
- `int Student::totalStudents = 0;` outside the class defines it and sets it to 0. Forget this line and the linker will complain about an undefined reference. I have stared at that linker error more than once.
- The constructor does `++totalStudents`. The destructor does `--totalStudents`. Together they keep an honest live count.
- `Student::getTotal()` calls the static function through the class name, with no object at all. That works before any student exists.
- `s3` is created inside a block. When the block ends, `s3` is destroyed, the count drops from 3 back to 2, and the output proves it.
- A static function cannot use `name`, because `name` belongs to a specific student and the static function has no specific student. Try it and the compiler will say so.

Static is also useful for constants shared by the class, like `static constexpr int maxStudents = 500;`. A `constexpr` static can be initialized inside the class, no outside definition needed.

## A picture of it

```mermaid
classDiagram
    class Student {
        -string name
        -static int totalStudents
        +Student(name)
        +~Student()
        +static getTotal() int
        +introduce()
    }
```

One box per object holds `name`. The `totalStudents` box sits beside the class itself, shared by all of them.

## Common mistakes

1. **Forgetting the outside definition.** The declaration inside the class is not enough for a non-constexpr static data member. The linker error is the clue.
2. **Using a non-static member inside a static function.** There is no `this` in a static function. Pass the object in as a parameter if you need one.
3. **Using static as a shortcut for a global variable.** A static member is still global state in disguise. It is fine for a count or a constant. It is a bad habit for everything else, because hidden shared state makes code hard to test.
4. **Thread safety.** If two threads create students at the same time, `++totalStudents` can race. In real multi-threaded code, that counter needs protection. For this section, just know the risk exists.

## Practice

1. Add `static constexpr int maxStudents = 3;` and refuse to create a fourth student in a sensible way. Where would that check live?
2. Add a static function that prints the total. Can it also print a student's name? Why not?
3. Count how many `Book` objects from note 06 exist at a given time, using the same pattern.

## Try it yourself

Work through [Task 8](../tasks/task8-static.md).
