#include <iostream>
#include <string>
#include <limits> // For numeric_limits
#include "UserManager.h"
#include "ComplaintSystem.h"
#include "EventManager.h"

using namespace std;

void printLogo() {
    cout << " ___  ___ __  __  ___   ___   _     _   ___ _____  _  " << endl;
    cout << "/ __||_ _|| |/ / |_ _| | _ \\ /_\\   /_\\ | _ |_   _|/_\\" << endl;
    cout << "| (_| | | | ' <   | |  |   // _ \\ / _ \\| _ \\ | | / _ \\" << endl;
    cout << "\\___||___||_|\\_\\ |___| |_|_/_/ \\_/_/ \\_\\___/ |_|/_/ \\_\\" << endl;
    cout << endl;
}

void showMenu() {
    printLogo();
    cout << "=== GIKI Raabta ===\n";
    cout << "1. Login\n";
    cout << "2. Register\n";
    cout << "3. Exit\n";
    cout << "Enter choice: ";
}

void registerUser(UserManager& userManager) {
    string username, password, rollNumber, role;
    cout << "Enter Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;
    cout << "Enter Roll Number: ";
    cin >> rollNumber;
    cout << "Enter Role (student/admin): ";
    cin >> role;

    User newUser(username, password, rollNumber, role);
    if (userManager.registerUser(newUser)) {
        cout << "Registration Successful!\n";
    } else {
        cout << "Registration Failed: User already exists!\n";
    }
}

User* loginUser(UserManager& userManager) {
    string username, password;
    cout << "Enter Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;

    User* user = userManager.loginUser(username, password);
    if (user) {
        cout << "Welcome " << user->getUsername() << " (" << user->getRole() << ")!\n";
        return user;
    } else {
        cout << "Login Failed: Invalid credentials.\n";
        return nullptr;
    }
}

void studentDashboard(User* user, ComplaintSystem& system, EventManager& eventManager) {
    int choice;
    while (true) {
        cout << "\n--- Student Dashboard (" << user->getUsername() << ") ---\n";
        cout << "1. Lodge Complaint\n";
        cout << "2. View Events\n";
        cout << "3. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string type, desc;
            cout << "Enter Complaint Type (Emergency/Electricity/WiFi/Other): ";
            cin >> type;
            cout << "Enter Description (one line): ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, desc);
            
            system.lodgeComplaint(user->getUsername(), desc, type);
        } else if (choice == 2) {
            eventManager.viewEvents();
        } else if (choice == 3) {
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

void adminDashboard(User* user, ComplaintSystem& system, EventManager& eventManager) {
    int choice;
    while (true) {
        cout << "\n--- Admin Dashboard (" << user->getUsername() << ") ---\n";
        // User requested: [1. View/Resolve High Priority Complaints, 2. Post Event, 3. Logout]
        cout << "1. View/Resolve High Priority Complaints\n"; 
        cout << "2. Post Event\n";
        cout << "3. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            // Combining View pending count with Resolve Next action
            system.printAllComplaints(); // Show list first
            cout <<	"\nResolving highest priority...\n";
            system.resolveNext();         // Then resolve top one
        } else if (choice == 2) {
            string title, date, desc;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            cout << "Enter Event Title: ";
            getline(cin, title);
            cout << "Enter Event Date: ";
            getline(cin, date);
            cout << "Enter Event Description: ";
            getline(cin, desc);

            eventManager.addEvent(title, date, desc);
        } else if (choice == 3) {
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

int main() {
    UserManager userManager;
    ComplaintSystem complaintSystem;
    EventManager eventManager;
    int choice;

    while (true) {
        showMenu();
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
        case 1: {
            User* user = loginUser(userManager);
            if (user) {
                if (user->getRole() == "student") {
                    studentDashboard(user, complaintSystem, eventManager);
                } else if (user->getRole() == "admin") {
                    adminDashboard(user, complaintSystem, eventManager);
                } else {
                    cout << "Unknown role. Logging out.\n";
                }
            }
            break;
        }
        case 2:
            registerUser(userManager);
            break;
        case 3:
            cout << "Exiting GIKI Raabta. Goodbye!\n";
            return 0;
        default:
            cout << "Invalid choice! Try again.\n";
        }
    }
    return 0;
}
