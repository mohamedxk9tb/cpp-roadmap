# 02-OOP - Medium Problems

Six problems for the second pass, once the notes feel familiar. Each one combines two or three ideas. Compile with `g++ -std=c++20 -Wall -Wextra` and fix every warning.

## 1. A shape hierarchy with a twist

Build an abstract `Shape` with pure virtual `area()` and `perimeter()`. Add `Circle`, `Rectangle`, and `Triangle`. Store a mix of them in a `std::vector<std::unique_ptr<Shape>>`, print each area and perimeter, and print the total area. Add a `Triangle` that validates its sides: if the three sides cannot form a triangle, set them to 3, 4, and 5.

Hint: triangle inequality is the check: each side must be smaller than the sum of the other two. The validation belongs in the constructor.

## 2. A student record that moves

Write a `Student` class with a name and a `std::vector<int>` of grades. Add a move constructor and move assignment operator, both `noexcept`, and delete the copy constructor and copy assignment operator. Write a function `makeTopStudent()` that builds a student and returns it by value. In `main`, move the result into a new variable and print the grade count before and after the move.

Hint: declaring a move constructor suppresses the implicit copy constructor, but write `= delete` explicitly so the intent is clear. See notes 06 and 11.

## 3. A small library

Write a `Book` class and a `Library` class. The library holds a `std::vector<Book>`, and has `addBook`, `findByTitle` (returns a pointer to the book, or `nullptr` if it is not there), and `listBooks`. Searching should not copy the books.

Hint: `findByTitle` returning a pointer into the vector is fine while the vector is not modified. Think about what happens to that pointer if you add more books and the vector reallocates.

## 4. A generic stack

Write a class template `Stack<T>` with `push`, `pop`, `top`, `empty`, and `size`. `pop` should throw or handle the empty case in a way you document. Test it with `int` and with `std::string`. Keep the whole template in one header file.

Hint: the full template must live in the header, or the linker will fail when you use it from another file. See note 12.

## 5. Employees and pay

Build a base class `Employee` with a name and a pure virtual `monthlyPay()` function. Add `SalariedEmployee` with a fixed monthly salary, and `HourlyEmployee` with an hourly rate and hours worked. Add a `Manager` that inherits from `SalariedEmployee` and adds a bonus to the pay. Store them in one vector of smart pointers and print each name and pay.

Hint: `Manager` overriding `monthlyPay` should call the base version and add the bonus, not duplicate the salary logic.

## 6. A file logger that cleans up

Write a `Logger` class that opens a file in its constructor and closes it in its destructor. It should have a `log(std::string message)` function that writes a line. Make the class non-copyable (delete the copy constructor and copy assignment operator) but movable. In `main`, create a logger inside a block, write two lines, let the block end, then open the file and check the lines are there.

Hint: use `std::ofstream` as a member. An `ofstream` is already non-copyable, so the compiler will help you: try to copy the logger and see what happens.
