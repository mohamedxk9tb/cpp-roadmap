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
