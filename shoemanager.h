#ifndef SHOEMANAGER_H
#define SHOEMANAGER_H

#include "Shoe.h"
#include "UserManager.h"
#include <vector>
#include <string>

using namespace std;

class ShoeManager {
private:
    vector<Shoe> shoes;
    string shoesFile;
    int nextId;

    void loadShoes();
    void saveShoes();
    int generateId();

public:
    ShoeManager();

    void displayAllShoes() const;
    void addShoe();
    void updateShoe();
    void deleteShoe();
    void searchShoes() const;
    void buyShoes(UserManager& userManager);
};

#endif
