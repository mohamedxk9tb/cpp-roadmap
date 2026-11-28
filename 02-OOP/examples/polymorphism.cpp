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
