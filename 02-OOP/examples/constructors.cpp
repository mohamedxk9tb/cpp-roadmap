#include <iostream>
#include <string>

class Book {
private:
    std::string title;
    std::string author;
    int pages = 0;

public:
    Book() : title("Untitled"), author("Unknown"), pages(0) {
        std::cout << "Default book created.\n";
    }

    Book(std::string t, std::string a, int p)
        : title(t), author(a), pages(p) {
        if (pages < 0) {
            pages = 0;
        }
    }

    Book(const Book& other)
        : title(other.title), author(other.author), pages(other.pages) {
        std::cout << "Copied: " << title << "\n";
    }

    void print() const {
        std::cout << title << " by " << author
                  << " (" << pages << " pages)\n";
    }
};

int main() {
    Book b1;
    b1.print();

    Book b2{"Dune", "Frank Herbert", 412};
    b2.print();

    Book b3 = b2;
    b3.print();
}
