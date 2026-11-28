#include <fstream>
#include <iostream>
#include <string>

struct User {
    std::string username;
    std::string password;
};

bool saveUser(const User& user, const std::string& filename) {
    std::ofstream outFile(filename, std::ios::app);
    if (!outFile) {
        return false;
    }
    outFile << user.username << "," << user.password << "\n";
    return true;
}

bool checkLogin(const std::string& username, const std::string& password,
                const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        return false;
    }
    std::string line;
    while (std::getline(inFile, line)) {
        std::size_t comma = line.find(',');
        if (comma == std::string::npos) {
            continue;
        }
        std::string savedUser = line.substr(0, comma);
        std::string savedPass = line.substr(comma + 1);
        if (savedUser == username && savedPass == password) {
            return true;
        }
    }
    return false;
}

int main() {
    const std::string filename = "users.txt";

    while (true) {
        std::cout << "\n--- Login System ---\n";
        std::cout << "1. Register\n";
        std::cout << "2. Login\n";
        std::cout << "3. Quit\n";
        std::cout << "Choose an option: ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::string junk;
            std::getline(std::cin, junk);
            std::cout << "Please enter 1, 2, or 3.\n";
            continue;
        }
        std::cin.ignore();

        if (choice == 3) {
            std::cout << "Goodbye!\n";
            break;
        }

        std::string username;
        std::string password;
        std::cout << "Username: ";
        std::getline(std::cin, username);
        std::cout << "Password: ";
        std::getline(std::cin, password);

        if (username.empty() || password.empty()) {
            std::cout << "Username and password cannot be empty.\n";
            continue;
        }
        if (username.find(',') != std::string::npos) {
            std::cout << "Username cannot contain a comma.\n";
            continue;
        }

        if (choice == 1) {
            User user{username, password};
            if (saveUser(user, filename)) {
                std::cout << "Registered. Welcome, " << username << "!\n";
            } else {
                std::cout << "Could not save. Check the file and try again.\n";
            }
        } else if (choice == 2) {
            if (checkLogin(username, password, filename)) {
                std::cout << "Login successful. Welcome back, " << username << "!\n";
            } else {
                std::cout << "Wrong username or password.\n";
            }
        } else {
            std::cout << "Invalid choice.\n";
        }
    }
    return 0;
}
