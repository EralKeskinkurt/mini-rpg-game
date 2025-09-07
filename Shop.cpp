#include "Shop.h"
#include "Item.h"
#include <iostream>
#include <vector>

void Shop::addItem(Item* item) {
	items.push_back(item);
}


void Shop::showItems() const {
    std::cout << "== Shop Items ==\n";
    for (size_t i = 0; i < items.size(); i++) {
        std::cout << i << ". " << items[i]->getName()
            << " - " << items[i]->getPrice() << " coin\n";
    }
}