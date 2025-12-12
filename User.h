#ifndef USER_H
#define USER_H

#include <string>

using namespace std;

class User {
public:
    User();
    User(string username, string password, string rollNumber, string role);

    string getUsername() const;
    string getPassword() const;
    string getRollNumber() const;
    string getRole() const;

private:
    string username;
    string password;
    string rollNumber;
    string role;
};

#endif // USER_H
