#include "UserManager.h"
#include <fstream>
#include <iostream>

UserManager::UserManager() {
    loadUsers();
}

UserManager::~UserManager() {
    saveUsers();
}

void UserManager::loadUsers() {
    ifstream inFile(filename);
    if (!inFile) {
        return; // File might not exist yet
    }

    string username, password, rollNumber, role;
    while (inFile >> username >> password >> rollNumber >> role) {
        User user(username, password, rollNumber, role);
        users[username] = user;
    }
    inFile.close();
}

void UserManager::saveUsers() {
    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Error opening file for saving!" << endl;
        return;
    }

    for (const auto& pair : users) {
        const User& user = pair.second;
        outFile << user.getUsername() << " " << user.getPassword() << " " 
                << user.getRollNumber() << " " << user.getRole() << endl;
    }
    outFile.close();
}

bool UserManager::registerUser(const User& user) {
    if (users.find(user.getUsername()) != users.end()) {
        return false; // User already exists
    }
    users[user.getUsername()] = user;
    return true;
}

User* UserManager::loginUser(const string& username, const string& password) {
    auto it = users.find(username);
    if (it != users.end() && it->second.getPassword() == password) {
        return &(it->second);
    }
    return nullptr;
}
