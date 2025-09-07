#ifndef ITEM_H
#define ITEM_H

#include <string>

class Player; // Forward declaration

class Item {
private:
    std::string name;
    std::string itemCategory;
    std::string type;
    bool canBeEquipped;
    int value;
    int price;

public:
    Item() : name(""), itemCategory(""), type(""), canBeEquipped(false), value(0), price(0) {}
    Item(const std::string& n, const std::string& c, const std::string& t, bool equip, int v, int p)
        : name(n), itemCategory(c), type(t), canBeEquipped(equip), value(v), price(p) {
    }

    const std::string& getName() const { return name; }
    const std::string& getType() const { return type; }
    int getValue() const { return value; }
    const std::string& getCategory() const { return itemCategory; }
    bool getCanBeEquipped() const { return canBeEquipped; }
    int getPrice() const { return price; }

    void effect(Player& player);
};

#endif
