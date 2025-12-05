#ifndef SHOE_H
#define SHOE_H

#include <string>

using namespace std;

class Shoe {
private:
    int id;
    string brand;
    string model;
    int size;
    double price;
    int quantity;

public:
    Shoe();
    Shoe(int id, const string& brand, const string& model, int size, double price, int quantity);

    int getId() const;
    string getBrand() const;
    string getModel() const;
    int getSize() const;
    double getPrice() const;
    int getQuantity() const;

    void setId(int id);
    void setBrand(const string& brand);
    void setModel(const string& model);
    void setSize(int size);
    void setPrice(double price);
    void setQuantity(int quantity);

    void display() const;
    static void displayTableHeader();
};

#endif
