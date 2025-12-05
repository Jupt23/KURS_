#include "ShoeManager.h"
#include "Shoe.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cctype>
#include <iomanip>

ShoeManager::ShoeManager() : shoesFile("shoes.txt"), nextId(1) {
    loadShoes();
}

void ShoeManager::loadShoes() {
    ifstream file(shoesFile);
    if (!file.is_open()) return;

    int id, size, quantity;
    string brand, model;
    double price;

    while (file >> id >> brand >> model >> size >> price >> quantity) {
        shoes.push_back(Shoe(id, brand, model, size, price, quantity));
        nextId = max(nextId, id + 1);
    }
    file.close();
}

void ShoeManager::saveShoes() {
    ofstream file(shoesFile);
    for (const auto& shoe : shoes) {
        file << shoe.getId() << " " << shoe.getBrand() << " "
            << shoe.getModel() << " " << shoe.getSize() << " "
            << shoe.getPrice() << " " << shoe.getQuantity() << endl;
    }
    file.close();
}

int ShoeManager::generateId() {
    return nextId++;
}

void ShoeManager::displayAllShoes() const {
    cout << "КАТАЛОГ ОБУВИ" << endl;
    if (shoes.empty()) {
        cout << "Обуви нет в наличии." << endl;
        return;
    }

    Shoe::displayTableHeader();

    for (const auto& shoe : shoes) {
        shoe.display();
    }
}

void ShoeManager::addShoe() {
    string brand, model;
    int size, quantity;
    double price;

    cout << "ДОБАВЛЕНИЕ ОБУВИ" << endl;
    cout << "Бренд: ";
    cin >> brand;
    cout << "Модель: ";
    cin >> model;
    cout << "Размер: ";
    cin >> size;
    cout << "Цена: ";
    cin >> price;
    cout << "Количество: ";
    cin >> quantity;

    shoes.push_back(Shoe(generateId(), brand, model, size, price, quantity));
    saveShoes();
    cout << "Обувь успешно добавлена!" << endl;
}

void ShoeManager::updateShoe() {
    int id;
    cout << "ОБНОВЛЕНИЕ ОБУВИ" << endl;
    cout << "Введите ID обуви для обновления: ";
    cin >> id;

    for (auto& shoe : shoes) {
        if (shoe.getId() == id) {
            string brand, model;
            int size, quantity;
            double price;

            cout << "Новый бренд: ";
            cin >> brand;
            cout << "Новая модель: ";
            cin >> model;
            cout << "Новый размер: ";
            cin >> size;
            cout << "Новая цена: ";
            cin >> price;
            cout << "Новое количество: ";
            cin >> quantity;

            shoe.setBrand(brand);
            shoe.setModel(model);
            shoe.setSize(size);
            shoe.setPrice(price);
            shoe.setQuantity(quantity);

            saveShoes();
            cout << "Обувь успешно обновлена!" << endl;
            return;
        }
    }

    cout << "Обувь с ID " << id << " не найдена!" << endl;
}

void ShoeManager::deleteShoe() {
    int id;
    cout << "УДАЛЕНИЕ ОБУВИ" << endl;
    cout << "Выберите модель из каталога!" << endl;
    cout << endl;
    displayAllShoes();

    if (shoes.empty()) {
        cout << "\nКаталог пуст! Невозможно совершить удаление." << endl;
        return;
    }
    cout << endl;
    cout << "Введите ID обуви для удаления: ";
    cin >> id;

    auto it = remove_if(shoes.begin(), shoes.end(),
        [id](const Shoe& shoe) { return shoe.getId() == id; });

    if (it != shoes.end()) {
        shoes.erase(it, shoes.end());
        saveShoes();
        cout << "Обувь успешно удалена!" << endl;
    }
    else {
        cout << "Обувь с ID " << id << " не найдена!" << endl;
    }
}

string toLower(const string& str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) { return tolower(c); });
    return result;
}

void ShoeManager::searchShoes() const {
    string searchTerm;
    cout << "ПОИСК ОБУВИ" << endl;
    cout << "Введите бренд или модель для поиска: ";

    cin.ignore();
    getline(cin, searchTerm);

    // Преобразуем поисковый запрос в нижний регистр один раз
    string searchTermLower = toLower(searchTerm);

    bool found = false;

    for (const auto& shoe : shoes) {
        string brandLower = toLower(shoe.getBrand());
        string modelLower = toLower(shoe.getModel());

        if (brandLower.find(searchTermLower) != string::npos ||
            modelLower.find(searchTermLower) != string::npos) {
            cout << "\n";
            Shoe::displayTableHeader();
            shoe.display();
            found = true;
        }
    }

    if (!found) {
        cout << "\nОбувь не найдена!" << endl;
    }
}
void ShoeManager::buyShoes(UserManager& userManager) {
    int id, quantity;

    cout << "ПОКУПКА ОБУВИ" << endl;
    cout << "Выберите модель из каталога!" << endl;
    cout << endl;

    displayAllShoes();

    if (shoes.empty()) {
        cout << "\nКаталог пуст! Невозможно совершить покупку." << endl;
        return;
    }

    cout << string(69, '-') << endl;

    while (true) {
        cout << "Введите ID обуви: ";
        if (!(cin >> id)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Введите целое число." << endl;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        bool idExists = false;
        for (const auto& shoe : shoes) {
            if (shoe.getId() == id) {
                idExists = true;
                break;
            }
        }

        if (idExists) {
            break;
        }
        else {
            cout << "Ошибка! Обуви с ID " << id << " не существует." << endl;
            cout << "Пожалуйста, введите корректный ID из каталога." << endl;
        }
    }

    Shoe* selectedShoe = nullptr;
    for (auto& shoe : shoes) {
        if (shoe.getId() == id) {
            selectedShoe = &shoe;
            break;
        }
    }

    if (!selectedShoe) {
        cout << "Ошибка! Не удалось найти обувь с ID " << id << endl;
        return;
    }

    while (true) {
        cout << "Введите количество: ";
        if (!(cin >> quantity)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Введите целое число." << endl;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (quantity <= 0) {
            cout << "Ошибка! Количество должно быть больше 0." << endl;
            continue;
        }

        if (quantity > selectedShoe->getQuantity()) {
            cout << "Недостаточно товара в наличии!" << endl;
            cout << "Доступно: " << selectedShoe->getQuantity() << " шт." << endl;
            cout << "Хотите ввести другое количество? (y/n): ";

            char choice;
            cin >> choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (choice == 'y' || choice == 'Y') {
                continue;
            }
            else {
                cout << "Покупка отменена." << endl;
                return;
            }
        }

        break;
    }

    double total = selectedShoe->getPrice() * quantity;

    cout << endl;
    cout << "ПОДТВЕРЖДЕНИЕ ПОКУПКИ" << endl;
    cout << "Вы покупаете: " << selectedShoe->getBrand() << " " << selectedShoe->getModel() << endl;
    cout << "Размер: " << selectedShoe->getSize() << endl;
    cout << "Цена за шт.: " << fixed << setprecision(2) << selectedShoe->getPrice() << " BYN" << endl;
    cout << "Количество: " << quantity << " шт." << endl;
    cout << "Общая сумма: " << fixed << setprecision(2) << total << " BYN" << endl;
    cout << string(40, '-') << endl;

    while (true) {
        cout << "Подтвердить покупку? (y/n): ";
        char confirm;
        cin >> confirm;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (confirm == 'y' || confirm == 'Y') {
            selectedShoe->setQuantity(selectedShoe->getQuantity() - quantity);
            saveShoes();

            userManager.addPurchase(selectedShoe->getBrand(),
                selectedShoe->getModel(),
                selectedShoe->getSize(),
                selectedShoe->getPrice(),
                quantity);

            cout << "\nПОКУПКА УСПЕШНО ЗАВЕРШЕНА!" << endl;
            cout << "Сумма к оплате: " << fixed << setprecision(2) << total << " BYN" << endl;
            cout << "Спасибо за покупку!" << endl;
            break;
        }
        else if (confirm == 'n' || confirm == 'N') {
            cout << "Покупка отменена." << endl;
            break;
        }
        else {
            cout << "Неверный ввод. Пожалуйста, введите 'y' (да) или 'n' (нет)." << endl;
        }
    }

    cout << endl;
}
