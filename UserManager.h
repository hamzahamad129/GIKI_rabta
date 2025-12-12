#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <unordered_map>
#include <string>
#include "User.h"

using namespace std;

class UserManager {
public:
    UserManager();
    ~UserManager();

    void loadUsers();
    void saveUsers();
    bool registerUser(const User& user);
    User* loginUser(const string& username, const string& password);

private:
    unordered_map<string, User> users;
    const string filename = "users.txt";
};

#endif // USERMANAGER_H
