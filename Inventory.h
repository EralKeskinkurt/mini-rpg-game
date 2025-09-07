// Inventory.h
#ifndef INVENTORY_H
#define INVENTORY_H

#include <vector>
#include "Item.h"

class Inventory {
private:
    std::vector<Item*> items; // pointer uyumlu
public:
    void addItem(Item* item);      // sadece deklarasyon
    const std::vector<Item*>& getItems() const { return items; }
    void showItems() const;
    int size() const;
};

#endif
