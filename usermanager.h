#ifndef USERMANAGER_H
#define USERMANAGER_H

#include "User.h"
#include <vector>
#include <string>

using namespace std;

class UserManager {
private:
    vector<User> users;
    User* currentUser;
    string usersFile;
    string purchasesFile;

    void loadUsers();
    void saveUsers();

public:
    UserManager();
    ~UserManager();

    bool registerUser();
    bool login();
    void logout();
    bool isLoggedIn() const;
    bool isAdmin() const;
    User* getCurrentUser();
    void displayUsers() const;

    // Новые функции для работы с покупками
    void addPurchase(const string& brand, const string& model,
        int size, double price, int quantity);
    void displayUserPurchases() const;
    void displayAllPurchases() const;
};

#endif
