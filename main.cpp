#include "UserManager.h"
#include "ShoeManager.h"
#include <iostream>
#include <limits>
#define NOMINMAX  // Предотвращает определение макросов min и max
#define WIN32_LEAN_AND_MEAN  // Исключает редко используемые компоненты Windows.h
#include <windows.h>

using namespace std;

int getIntInput() {
    int value;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Неверный ввод. Пожалуйста, введите число: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

double getDoubleInput() {
    double value;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Неверный ввод. Пожалуйста, введите число: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    UserManager userManager;
    ShoeManager shoeManager;
    int choice;

    do {
        cout << "ОБУВНОЙ МАГАЗИН" << endl;
        cout << "1. Регистрация" << endl;
        cout << "2. Вход" << endl;
        cout << "3. Выход из программы" << endl;
        cout << "Выберите действие: ";
        choice = getIntInput();
        cout << "\n";

        switch (choice) {
        case 1:
            userManager.registerUser();
            break;
        case 2:
            if (userManager.login()) {
                int userChoice;
                do {
                    if (userManager.isAdmin()) {
                        cout << endl;
                        cout << "ПАНЕЛЬ АДМИНИСТРАТОРА" << endl;
                        cout << "1. Просмотр каталога" << endl;
                        cout << "2. Поиск обуви" << endl;
                        cout << "3. Покупка обуви" << endl;
                        cout << "4. Добавить обувь" << endl;
                        cout << "5. Обновить обувь" << endl;
                        cout << "6. Удалить обувь" << endl;
                        cout << "7. Просмотр пользователей" << endl;
                        cout << "8. История всех покупок" << endl;
                        cout << "0. Выход" << endl;
                    }
                    else {
                        cout << endl;
                        cout << "ПОЛЬЗОВАТЕЛЬСКОЕ МЕНЮ" << endl;
                        cout << "1. Просмотр каталога" << endl;
                        cout << "2. Поиск обуви" << endl;
                        cout << "3. Покупка обуви" << endl;
                        cout << "4. Мои покупки" << endl;
                        cout << "0. Выход" << endl;
                    }

                    cout << "Выберите действие: ";
                    userChoice = getIntInput();
                    cout << "\n";

                    switch (userChoice) {
                    case 1:
                        shoeManager.displayAllShoes(); cout << endl;
                        break;
                    case 2:
                        shoeManager.searchShoes(); cout << endl;
                        break;
                    case 3:
                        shoeManager.buyShoes(userManager); cout << endl;
                        break;
                    case 4:
                        if (userManager.isAdmin()) {
                            shoeManager.addShoe(); cout << endl;
                        }
                        else {
                            userManager.displayUserPurchases();
                        }
                        break;
                    case 5:
                        if (userManager.isAdmin()) {
                            shoeManager.updateShoe(); cout << endl;
                        }
                        else {
                            cout << "Неверный выбор!" << endl;
                        }
                        break;
                    case 6:
                        if (userManager.isAdmin()) {
                            shoeManager.deleteShoe(); cout << endl;
                        }
                        else {
                            cout << "Неверный выбор!" << endl;
                        }
                        break;
                    case 7:
                        if (userManager.isAdmin()) {
                            userManager.displayUsers(); cout << endl;
                        }
                        else {
                            cout << "Неверный выбор!" << endl;
                        }
                        break;
                    case 8:
                        if (userManager.isAdmin()) {
                            userManager.displayAllPurchases(); cout << endl;
                        }
                        else {
                            cout << "Неверный выбор!" << endl;
                            cout << endl;
                        }
                        break;
                    case 0:
                        userManager.logout();
                        break;
                    default:
                        cout << "Неверный выбор! Пожалуйста, выберите действие из меню." << endl;
                    }

                    if (userChoice != 0) {
                    }
                } while (userChoice != 0);
            }
            else {
            }
            break;
        case 3:
            cout << "До свидания!" << endl;
            break;
        default:
            cout << "Неверный выбор!" << endl;
        }
    } while (choice != 3);

    return 0;
}
