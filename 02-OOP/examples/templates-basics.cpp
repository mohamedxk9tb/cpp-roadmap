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
