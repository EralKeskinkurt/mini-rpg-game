#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Inventory.h"

class Item; // Forward declaration

class Player {
private:
    std::string name;
    int hp = 100;
    int attack = 10;
    int defense = 1;

    int level = 1;
    int xp = 0;
    int essentialXp = 50;

    Item* weapon = nullptr;
    Item* chestplate = nullptr;
    Item* helmet = nullptr;
    Item* shield = nullptr;
    Item* shouse = nullptr;

    int coin = 10;
    Inventory inventory;

public:
    Player(const std::string& name);

    const std::string& getName() const;
    void takeDamage(int dmg);
    int getHp() const;
    int getAttack() const;
    int getDefense() const;
    int getLevel() const;
    int getXp() const;
    int getEssentialXp() const;

    bool isAlive() const;
    void showStats() const;
    void takeCoinReward(int coinRew);
    void takeXpReward(int xpRew);
    void usePotion();

    Inventory& getInventory();

    void buyItem(Item* item);
    void equipItem(Item* item);
    void showEquippedItem();

    int getCoin() const { return coin; }
};

#endif
