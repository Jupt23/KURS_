#ifndef USER_H
#define USER_H

#include <string>

using namespace std;

class User {
private:
    string username;
    string password;
    bool isAdmin;

public:
    User();
    User(const string& username, const string& password, bool isAdmin = false);

    string getUsername() const;
    string getPassword() const;
    bool getIsAdmin() const;

    void setUsername(const string& username);
    void setPassword(const string& password);
    void setIsAdmin(bool isAdmin);

    bool authenticate(const string& password) const;
};

#endif
