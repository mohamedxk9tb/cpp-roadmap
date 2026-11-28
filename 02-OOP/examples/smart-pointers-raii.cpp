#include <iostream>
#include <memory>
#include <string>

class Report {
private:
    std::string title;

public:
    explicit Report(std::string t) : title(t) {
        std::cout << "Report " << title << " created.\n";
    }

    ~Report() {
        std::cout << "Report " << title << " destroyed.\n";
    }

    void print() const {
        std::cout << "Reading " << title << ".\n";
    }
};

void useUnique() {
    auto report = std::make_unique<Report>("Grades");
    report->print();
}

void useShared() {
    auto a = std::make_shared<Report>("Budget");
    {
        auto b = a;
        std::cout << "Owners: " << a.use_count() << "\n";
        b->print();
    }
    std::cout << "Owners after block: " << a.use_count() << "\n";
}

int main() {
    std::cout << "--- unique_ptr ---\n";
    useUnique();
    std::cout << "--- shared_ptr ---\n";
    useShared();
    std::cout << "--- weak_ptr ---\n";
    std::weak_ptr<Report> watcher;
    {
        auto owner = std::make_shared<Report>("Plan");
        watcher = owner;
        if (auto locked = watcher.lock()) {
            locked->print();
        }
    }
    if (watcher.expired()) {
        std::cout << "The report is gone, watcher knows it.\n";
    }
}
