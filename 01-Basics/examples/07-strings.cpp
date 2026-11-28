#include <iostream>
#include <string>

int main() {
    std::string first = "Mohamed";
    std::string last = "Kotb";
    std::string full = first + " " + last;
    std::cout << full << "\n";
    std::cout << "Length: " << full.length() << "\n";

    std::string sentence = "I love C++ programming";
    std::size_t pos = sentence.find("C++");
    if (pos != std::string::npos) {
        std::cout << "Found C++ at position " << pos << "\n";
    }
    sentence.replace(7, 3, "Python");
    std::cout << sentence << "\n";
    return 0;
}
