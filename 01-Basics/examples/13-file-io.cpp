#include <fstream>
#include <iostream>
#include <string>

int main() {
    {
        std::ofstream outFile("notes.txt");
        if (!outFile) {
            std::cout << "Could not open notes.txt for writing.\n";
            return 1;
        }
        outFile << "Hello, file!\n";
        outFile << "Second line.\n";
        outFile << "Score: " << 95 << "\n";
    }
    std::ifstream inFile("notes.txt");
    if (!inFile) {
        std::cout << "Could not open notes.txt for reading.\n";
        return 1;
    }
    std::string line;
    while (std::getline(inFile, line)) {
        std::cout << "Read: " << line << "\n";
    }
    return 0;
}
