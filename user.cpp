#include "User.h"


User::User() : username(""), password(""), isAdmin(false) {}

User::User(const string& username, const string& password, bool isAdmin)
    : username(username), password(password), isAdmin(isAdmin) {
}

string User::getUsername() const {
    return username;
}

string User::getPassword() const {
    return password;
}

bool User::getIsAdmin() const {
    return isAdmin;
}

void User::setUsername(const string& username) {
    this->username = username;
}

void User::setPassword(const string& password) {
    this->password = password;
}

void User::setIsAdmin(bool isAdmin) {
    this->isAdmin = isAdmin;
}

bool User::authenticate(const string& password) const {
    return this->password == password;
}
