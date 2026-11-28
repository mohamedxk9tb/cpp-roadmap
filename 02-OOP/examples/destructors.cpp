#include <iostream>
#include <string>

class FileLogger {
private:
    std::string name;

public:
    explicit FileLogger(std::string n) : name(n) {
        std::cout << "Logger " << name << " opened.\n";
    }

    ~FileLogger() {
        std::cout << "Logger " << name << " closed.\n";
    }

    void log(const std::string& message) const {
        std::cout << "[" << name << "] " << message << "\n";
    }
};

void doWork() {
    FileLogger logger{"work"};
    logger.log("starting");
    logger.log("done");
}

int main() {
    std::cout << "Before scope.\n";
    doWork();
    std::cout << "After scope.\n";
}
