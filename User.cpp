#include "User.h"

User::User() {}

User::User(string username, string password, string rollNumber, string role)
    : username(username), password(password), rollNumber(rollNumber), role(role) {}

string User::getUsername() const {
    return username;
}

string User::getPassword() const {
    return password;
}

string User::getRollNumber() const {
    return rollNumber;
}

string User::getRole() const {
    return role;
}
