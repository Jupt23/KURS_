#define _CRT_SECURE_NO_WARNINGS
#include "UserManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <conio.h>

UserManager::UserManager() : currentUser(nullptr),
usersFile("users.txt"),
purchasesFile("purchases.txt") {
    loadUsers();
}

UserManager::~UserManager() {
    saveUsers();
}

void UserManager::loadUsers() {
    ifstream file(usersFile);
    if (!file.is_open()) {
        users.push_back(User("admin", "admin123", true));
        saveUsers();
        return;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string username, password;
        bool isAdmin;

        if (ss >> username >> password >> isAdmin) {
            users.push_back(User(username, password, isAdmin));
        }
    }
    file.close();

    if (users.empty()) {
        users.push_back(User("admin", "admin123", true));
        saveUsers();
    }
}

void UserManager::saveUsers() {
    ofstream file(usersFile);
    for (const auto& user : users) {
        file << user.getUsername() << " "
            << user.getPassword() << " "
            << user.getIsAdmin() << endl;
    }
    file.close();
}

void UserManager::addPurchase(const string& brand, const string& model,
    int size, double price, int quantity) {
    if (!currentUser) return;

    time_t now = time(0);
    tm* localTime = localtime(&now);
    char dateBuffer[11];
    strftime(dateBuffer, sizeof(dateBuffer), "%Y-%m-%d", localTime);
    string dateStr(dateBuffer);

    ofstream file(purchasesFile, ios::app);
    if (file.is_open()) {
        file << currentUser->getUsername() << " "
            << brand << " " << model << " "
            << size << " " << price << " "
            << quantity << " " << dateStr << endl;
        file.close();
    }
}

void UserManager::displayUserPurchases() const {
    if (!currentUser) {
        cout << "Вы не авторизованы!" << endl;
        return;
    }

    string username = currentUser->getUsername();
    cout << "ВАШИ ПОКУПКИ" << endl;

    ifstream file(purchasesFile);
    if (!file.is_open()) {
        cout << "У вас пока нет покупок." << endl;
        return;
    }

    string line;
    bool found = false;
    double totalSpent = 0.0;
    int purchaseCount = 0;

    cout << "\n";
    cout << left
        << setw(5) << "№" << "|"
        << setw(15) << "Бренд" << "|"
        << setw(15) << "Модель" << "|"
        << setw(8) << "Размер" << "|"
        << setw(12) << "Цена" << "|"
        << setw(6) << "Кол-во" << "|"
        << setw(14) << "Сумма" << "|"
        << setw(12) << "Дата"
        << endl;
    cout << string(95, '-') << endl;

    while (getline(file, line)) {
        stringstream ss(line);
        string fileUsername, brand, model, date;
        int size, quantity;
        double price;

        if (ss >> fileUsername >> brand >> model >> size >> price >> quantity >> date) {
            if (fileUsername == username) {
                double total = price * quantity;

                cout << left
                    << setw(5) << ++purchaseCount << "|"
                    << setw(15) << brand << "|"
                    << setw(15) << model << "|"
                    << setw(8) << size << "|"
                    << left << setw(8) << fixed << setprecision(2) << price << " BYN" << right << "|"
                    << setw(6) << quantity << "|"
                    << left << setw(10) << fixed << setprecision(2) << total << " BYN" << right << "|"
                    << setw(12) << date
                    << endl;

                totalSpent += total;
                found = true;
            }
        }
    }
    file.close();

    if (!found) {
        cout << "У вас пока нет покупок." << endl;
    }
    else {
        cout << endl;
        cout << "ВСЕГО ПОКУПОК: " << purchaseCount << endl;
        cout << "ОБЩАЯ СУММА: " << fixed << setprecision(2) << totalSpent << "BYN" << endl;
    }
}

void UserManager::displayAllPurchases() const {
    cout << "ИСТОРИЯ ВСЕХ ПОКУПОК" << endl;

    ifstream file(purchasesFile);
    if (!file.is_open()) {
        cout << "Покупок пока нет." << endl;
        return;
    }

    string line;
    bool found = false;
    double totalRevenue = 0.0;
    int totalPurchases = 0;

    string currentUser = "";
    double userTotal = 0.0;
    int userPurchaseCount = 0;

    while (getline(file, line)) {
        stringstream ss(line);
        string username, brand, model, date;
        int size, quantity;
        double price;

        if (ss >> username >> brand >> model >> size >> price >> quantity >> date) {
            double total = price * quantity;

            if (username != currentUser) {
                if (!currentUser.empty()) {
                    cout << "Итого для " << currentUser << ": "
                        << userPurchaseCount << " покупок на сумму $"
                        << fixed << setprecision(2) << userTotal << endl << endl;
                }
                currentUser = username;
                userTotal = 0.0;
                userPurchaseCount = 0;
                cout << "Пользователь: " << username << endl;
            }

            cout << left << setw(35) << "Товар:" << brand << " " << model << endl;
            cout << left << setw(35) << "Размер:" << size << endl;
            cout << left << setw(35) << "Цена:" << fixed << setprecision(2) << price << " BYN" << endl;
            cout << left << setw(35) << "Количество:" << quantity << " шт." << endl;
            cout << left << setw(35) << "Сумма:" << fixed << setprecision(2) << total << " BYN" << endl;
            cout << left << setw(35) << "Дата заказа:" << date << endl;
            cout << string(50, '-') << endl;


            userTotal += total;
            userPurchaseCount++;
            totalRevenue += total;
            totalPurchases++;
            found = true;
        }
    }

    if (!currentUser.empty()) {
        cout << "Итого для " << currentUser << ": "
            << userPurchaseCount << " покупок на сумму $"
            << fixed << setprecision(2) << userTotal << endl;
    }

    file.close();

    if (!found) {
        cout << "Покупок пока нет." << endl;
    }
    else {
        cout << "\nОБЩАЯ СТАТИСТИКА" << endl;
        cout << "Всего покупок: " << totalPurchases << endl;
        cout << "Общая выручка: $" << fixed << setprecision(2) << totalRevenue << endl;
    }
}

bool UserManager::registerUser() {
    string username, password;
    cout << "Регистрация" << endl;
    cout << "Введите имя пользователя: ";
    cin >> username;

    for (const auto& user : users) {
        if (user.getUsername() == username) {
            cout << "Пользователь с таким именем уже существует!" << endl;
            return false;
        }
    }

    cout << "Введите пароль: ";
#ifdef _WIN32
    // Прямо в функции для Windows
    password = "";
    char ch;
    while ((ch = _getch()) != 13) {
        if (ch == 8) {
            if (!password.empty()) {
                cout << "\b \b";
                password.pop_back();
            }
        }
        else {
            cout << '*';
            password += ch;
        }
    }
    cout << endl;
#else
    cin >> password;
#endif

    users.push_back(User(username, password, false));
    saveUsers();
    cout << "Регистрация успешна!" << endl;
    return true;
}

bool UserManager::login() {
    string username, password;
    cout << "Вход" << endl;
    cout << "Имя пользователя: ";
    cin >> username;
    cout << "Пароль: ";
#ifdef _WIN32
    // Прямо в функции для Windows
    password = "";
    char ch;
    while ((ch = _getch()) != 13) {
        if (ch == 8) {
            if (!password.empty()) {
                cout << "\b \b";
                password.pop_back();
            }
        }
        else {
            cout << '*';
            password += ch;
        }
    }
    cout << endl;
#else
    cin >> password;
#endif

    for (auto& user : users) {
        if (user.getUsername() == username && user.authenticate(password)) {
            currentUser = &user;
            cout << "Вход выполнен успешно!" << endl;
            cout << "Добро пожаловать, " << username << "!" << endl;
            if (user.getIsAdmin()) {
                cout << "ВЫ ВОШЛИ КАК АДМИНИСТРАТОР" << endl;
            }
            return true;
        }
    }

    cout << "Неверное имя пользователя или пароль!" << endl;
    return false;
}

void UserManager::logout() {
    currentUser = nullptr;
    cout << "Выход выполнен." << endl;
    cout << endl;
}

bool UserManager::isLoggedIn() const {
    return currentUser != nullptr;
}

bool UserManager::isAdmin() const {
    return currentUser && currentUser->getIsAdmin();
}

User* UserManager::getCurrentUser() {
    return currentUser;
}

void UserManager::displayUsers() const {
    cout << "Список пользователей" << endl;
    if (users.empty()) {
        cout << "Нет зарегистрированных пользователей." << endl;
        return;
    }

    cout << "\n";
    cout << left
        << setw(20) << "Имя пользователя" << "|"
        << setw(15) << "Роль" << "|"
        << endl;
    cout << string(37, '-') << endl;

    for (const auto& user : users) {
        cout << left
            << setw(20) << user.getUsername() << "|"
            << setw(15) << (user.getIsAdmin() ? "Админ" : "Пользователь") << "|"
            << endl;
    }

    cout << "\nВсего пользователей: " << users.size() << endl;
}
