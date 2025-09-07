// Shop.h
#ifndef SHOP_H
#define SHOP_H

#include <vector>
#include "Item.h"

class Shop {
private:
    std::vector<Item*> items;

public:
    Shop() = default;
    Shop(std::initializer_list<Item*> itemList) : items(itemList) {};

    void addItem(Item* item);
    void showItems() const;

    Item* getItem(int index) const { return items.at(index); }
    size_t size() const { return items.size(); };
};

#endif
