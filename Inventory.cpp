#include "Inventory.h"
#include "Item.h"
#include <iostream>
#include <vector>

void Inventory::addItem(Item* item) {
    items.push_back(item);
}

int Inventory::size() const {
    return static_cast<int>(items.size());
}

void Inventory::showItems() const {
    if (items.empty()) {
        std::cout << "=== Inventory is empty ===\n";
        return;
    }

    std::cout << "=== Inventory ===\n";
    for (int i = 0; i < items.size(); i++) {

        if (items[i]->getCanBeEquipped())
        {
            std::cout << i + 1 << ". " << items[i]->getName() << "\n";
            std::cout << "\n";
        }
        else {
            std::cout << i + 1 << ". " << items[i]->getName() << "\n";
            std::cout << "\n";
        }
        
    }
}