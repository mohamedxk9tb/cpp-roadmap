# 02-OOP - Exam

Time: 90 minutes. Total: 100 marks. No notes for Part A, notes allowed for Part C if you want a realistic open-book practice run. Write your code so it compiles with `g++ -std=c++20 -Wall -Wextra`.

## Part A - Multiple choice (10 questions, 3 marks each = 30)

1. What is the main difference between a class and an object?
   a) A class is an object with more functions
   b) A class is a blueprint, an object is an instance of it
   c) A class lives on the heap, an object lives on the stack
   d) There is no difference

2. Which access level lets derived classes see a member, but blocks outside code?
   a) public
   b) private
   c) protected
   d) friend

3. What happens if you call a virtual function through a base-class pointer to a derived object, and the derived class overrides it?
   a) The base version runs
   b) The derived version runs
   c) The program does not compile
   d) The program crashes

4. A class has a pure virtual function (`= 0`). Which statement is true?
   a) You can create objects of it, but you cannot inherit from it
   b) You cannot create objects of it directly
   c) It has no destructor
   d) It cannot have any data members

5. When does a destructor run for a stack object?
   a) When the program ends, always
   b) When the object goes out of scope
   c) Only when you call it yourself
   d) Never, unless you use `delete`

6. What is wrong with this line: `int Student::total;` is missing, and `total` is a static data member declared inside the class?
   a) Nothing, the declaration is enough
   b) The program compiles but the value is always garbage
   c) The linker reports an undefined reference
   d) The member becomes private

7. Which smart pointer should you reach for first, by default?
   a) `shared_ptr`, always
   b) `unique_ptr`
   c) `weak_ptr`
   d) A raw pointer

8. What does `std::move(x)` actually do?
   a) It moves the object and empties `x` by itself
   b) It casts `x` to an rvalue reference so a move can happen
   c) It copies `x` into a new location
   d) It deletes `x`

9. The Rule of Zero says:
   a) Never write a destructor
   b) If your members manage their own resources, let the compiler generate the special functions
   c) A class must have zero constructors
   d) Move semantics are not needed

10. Why must template definitions usually live in a header file?
    a) Because headers compile faster
    b) Because the compiler needs the full definition to generate each version when the template is used
    c) Because templates cannot have a .cpp file by law
    d) Because the linker needs them first

## Part B - Short answer (5 questions, 6 marks each = 30)

1. Explain encapsulation in your own words. Give one real example where a setter with validation saves the program from bad data.
2. A `Car` class has an `Engine` member. Is that inheritance or composition? Explain why, and write the one sentence that decides it.
3. What is object slicing, when does it happen, and how do you avoid it?
4. Explain RAII in three or four sentences. Then name one resource besides memory where RAII helps.
5. A class owns a raw pointer allocated with `new`. List the functions the Rule of Three says you need, and say what goes wrong if you write only the destructor.

## Part C - Coding and design (3 tasks, 40 marks total)

### Task C1 - Library book (12 marks)

Write a `Book` class with private `title`, `author`, and `isBorrowed` fields. Include a constructor, getters, a `borrow()` function that returns `false` if the book is already borrowed, and a `returnBook()` function. Add `operator<<` so a book prints as `Title by Author [borrowed]` or `Title by Author [available]`. Write a `main` that creates two books, borrows one twice, and prints both.

### Task C2 - Shapes and polymorphism (14 marks)

Write an abstract `Shape` class with a pure virtual `area()` and a virtual destructor. Write `Circle` and `Rectangle` classes that inherit from it. Store three shapes in a `std::vector<std::unique_ptr<Shape>>`, print each area, and print the total area. Explain in a comment why the destructor is virtual.

### Task C3 - A movable log buffer (14 marks)

Write a class `Log` that holds a `std::vector<std::string>` of messages. Add `add(std::string message)`, a `size()` function, and a move constructor and move assignment operator (mark them `noexcept`). Do not write a copy constructor. In `main`, create a log, add three messages, move it into a second log with `std::move`, and print both sizes. In a short comment, explain what happened to the first log after the move, and why deleting the copy operations (or leaving them out) is a reasonable design choice here.

## Marking scheme (out of 100)

| Part | Marks |
|------|-------|
| Part A - MCQs (10 x 3) | 30 |
| Part B - Short answer (5 x 6) | 30 |
| Part C1 - Book class | 12 |
| Part C2 - Shapes | 14 |
| Part C3 - Movable log | 14 |
| **Total** | **100** |

Grade guide: 85 and above is excellent, 70 to 84 is strong, 50 to 69 is a pass with gaps to revisit, below 50 means re-read notes 01 to 05 and 10 to 11, then retake the exam.
