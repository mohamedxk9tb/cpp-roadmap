#include <iostream>
#include <string>
#include <utility>
#include <vector>

class Buffer {
private:
    std::vector<int> data;

public:
    explicit Buffer(std::size_t size) : data(size, 0) {
        std::cout << "Built buffer of " << size << ".\n";
    }

    Buffer(const Buffer& other) : data(other.data) {
        std::cout << "Copied buffer of " << data.size() << ".\n";
    }

    Buffer(Buffer&& other) noexcept : data(std::move(other.data)) {
        std::cout << "Moved buffer.\n";
    }

    Buffer& operator=(const Buffer& other) {
        if (this != &other) {
            data = other.data;
        }
        std::cout << "Copy-assigned.\n";
        return *this;
    }

    Buffer& operator=(Buffer&& other) noexcept {
        if (this != &other) {
            data = std::move(other.data);
        }
        std::cout << "Move-assigned.\n";
        return *this;
    }

    std::size_t size() const {
        return data.size();
    }
};

Buffer makeBuffer() {
    return Buffer{1000};
}

int main() {
    Buffer a{100};
    Buffer b = a;
    std::cout << "b size: " << b.size() << "\n";

    Buffer c = std::move(a);
    std::cout << "c size: " << c.size() << "\n";
    std::cout << "a size after move: " << a.size() << "\n";

    Buffer d = makeBuffer();
    std::cout << "d size: " << d.size() << "\n";
}
