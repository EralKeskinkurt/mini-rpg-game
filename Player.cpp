#include "Player.h"
#include "Inventory.h"
#include "Item.h"
#include <iostream>
#include <vector>

Player::Player(const std::string& name) : name(name) {};

void Player::usePotion() {

    for (size_t i = 0; i < inventory.getItems().size(); i++)
    {
        std::cout << "---------------------" << std::endl;
        if (inventory.getItems()[i]->getCategory() == "POTION")
        {
            std::cout << i << ")" << inventory.getItems()[i]->getName() << " Potion\n" << std::endl;
            int choice;
            std::cout << "\nChoice A Potion: \n" << std::endl;
            std::cin >> choice;

            if (choice <= i)
            {
                hp += inventory.getItems()[i]->getValue();
                std::cout << "\nYour new health value: " << hp << std::endl;
                delete inventory.getItems()[i];
            }
            else {
                std::cout << "The selection must be between 0 and" << i - 1 << "\n" << std::endl;
            }
        }
    }
}

void Player::takeCoinReward(int coinRew) {
    coin += coinRew;
}

void Player::takeXpReward(int xpRew) {
    xp += xpRew;
    while (xp >= essentialXp) {
        xp -= essentialXp;        
        level++;                  
        essentialXp = static_cast<int>(essentialXp * level);
        std::cout << "Level up! Yeni level: " << level << "\n";
    }
}

bool Player::isAlive() const {
    return hp > 0;
}

void Player::takeDamage(int dmg) {
    dmg = dmg - defense;
    if (dmg <= 0) {
        dmg = 0;
        std::cout << "-Enemy dealt " << dmg << " damage to player" << std::endl;
    }
    else {
        hp -= dmg;
        if (hp < 0) hp = 0;
    }
   
}

const std::string& Player::getName() const {
    return name;
}

int Player::getAttack() const {
    return attack;
}

int Player::getDefense() const {
    return defense;
}

int Player::getEssentialXp() const {
    return essentialXp;
}

int Player::getHp() const {
    return hp;
}

int Player::getLevel() const {
    return level;
}

int Player::getXp() const {
    return xp;
}

Inventory& Player::getInventory() {
	return inventory; 
}

void Player::showStats() const {
    std::cout << "\n=== Welcome my RPG " <<  name << " ===\n";
    std::cout << "| Hp: " << hp << " | Attack: " << attack << "\n";
    std::cout << "| Defense: " << defense << " | Level: " << level << "\n"; 
    std::cout << "| Xp: " << xp << " | Essential Xp: " << essentialXp << "\n";
    std::cout << "Coin: " << coin << "\n";
}

void Player::equipItem(Item* item) {
    if (!item) return;

    if (item->getCanBeEquipped())
    {
        if (item->getCategory() == "WEAPON") {
            weapon = item;
            attack += item->getValue();
        }
        else if (item->getCategory() == "SHIELD") {
            shield = item;
            defense += item->getValue();
        }
        else if (item->getCategory() == "CHESTPLATE") {
            chestplate = item;
            defense += item->getValue();
        }
        else if (item->getCategory() == "HELMET") {
            helmet = item;
            defense += item->getValue();
        }
        else if (item->getCategory() == "SHOUSE") {
            shouse = item;
            defense += item->getValue();
        }
    }
}

void Player::showEquippedItem() {
    std::cout << "\n=== Equipped Items ===\n" << std::endl;
    weapon && std::cout << "Weapon: " << weapon->getName() << "\n" << std::endl;
    helmet && std::cout << "Helmet: " << helmet->getName() << "\n" << std::endl;
    chestplate && std::cout << "Chestplate: " << chestplate->getName() << "\n" << std::endl;
    shield && std::cout << "Shield: " << shield->getName() << "\n" << std::endl;
    shouse && std::cout << "Shouse: " << shouse->getName() << "\n" << std::endl;
    std::cout << "======================\n" << std::endl;
}

void Player::buyItem(Item* item) {
    if (!item) return;

    if (coin >= item->getPrice())
    {
        coin -= item->getPrice();
        inventory.addItem(item);
        std::cout << item->getName() << " has been added to your inventory.\n";
        std::cout << "You now have " << coin << " coins remaining.\n";
    }
    else {
        std::cout << "Not enough coins to obtain " << item->getName() << ".\n";
    }
}