#include "Shoe.h"
#include <iostream>
#include <iomanip>


Shoe::Shoe() : id(0), brand(""), model(""), size(0), price(0.0), quantity(0) {}

Shoe::Shoe(int id, const string& brand, const string& model, int size, double price, int quantity)
    : id(id), brand(brand), model(model), size(size), price(price), quantity(quantity) {
}

int Shoe::getId() const {
    return id;
}

string Shoe::getBrand() const {
    return brand;
}

string Shoe::getModel() const {
    return model;
}

int Shoe::getSize() const {
    return size;
}

double Shoe::getPrice() const {
    return price;
}

int Shoe::getQuantity() const {
    return quantity;
}

void Shoe::setId(int id) {
    this->id = id;
}

void Shoe::setBrand(const string& brand) {
    this->brand = brand;
}

void Shoe::setModel(const string& model) {
    this->model = model;
}

void Shoe::setSize(int size) {
    this->size = size;
}

void Shoe::setPrice(double price) {
    this->price = price;
}

void Shoe::setQuantity(int quantity) {
    this->quantity = quantity;
}

void Shoe::display() const {
    cout << left << setw(5) << id << "|"
        << setw(12) << brand << "|"
        << setw(18) << model << "|"
        << setw(8) << size << "|"
        << left << setw(10) << fixed << setprecision(2) << price << right << "BYN" << "|"
        << left << setw(8) << quantity
        << endl;
}

void Shoe::displayTableHeader() {
    cout << left
        << setw(5) << "ID" << "|"
        << setw(12) << "Бренд" << "|"
        << setw(18) << "Модель" << "|"
        << setw(8) << "Размер" << "|"
        << setw(13) << "Цена" << "|"
        << setw(8) << "Кол-во"
        << endl;
    cout << string(69, '-') << endl;
}
