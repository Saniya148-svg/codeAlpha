#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

bool userExists(const string& username) {
    ifstream file("users.txt");
    string line, storedUser, storedPass;
    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, storedUser, ',');
        getline(ss, storedPass, ',');
        if (storedUser == username) {
            return true;
        }
    }
    return false;
}

void registerUser() {
    string username, password;

    cout << "\n=== User Registration ===" << endl;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    if (username.empty() || password.empty()) {
        cout << "? Username or password cannot be empty!" << endl;
        return;
    }

    if (userExists(username)) {
        cout << "? Username already exists. Try another one!" << endl;
        return;
    }

    ofstream file("users.txt", ios::app);
    file << username << "," << password << endl;
    file.close();

    cout << "? Registration successful!" << endl;
}

void loginUser() {
    string username, password;

    cout << "\n=== User Login ===" << endl;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    ifstream file("users.txt");
    string line, storedUser, storedPass;
    bool found = false;

    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, storedUser, ',');
        getline(ss, storedPass, ',');
        if (storedUser == username && storedPass == password) {
            found = true;
            break;
        }
    }

    file.close();

    if (found)
        cout << "? Login successful! Welcome, " << username << "!" << endl;
    else
        cout << "? Invalid username or password!" << endl;
}

int main() {
    int choice;
    do {
        cout << "\n===== LOGIN & REGISTRATION SYSTEM =====" << endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            registerUser();
            break;
        case 2:
            loginUser();
            break;
        case 3:
            cout << "?? Exiting... Goodbye!" << endl;
            break;
        default:
            cout << "? Invalid choice! Try again." << endl;
        }
    } while (choice != 3);

    return 0;
}
