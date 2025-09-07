#include <iostream>
#include "Player.h"
#include "Location.h"
#include "Inventory.h"
#include "Item.h"
#include "Shop.h"
#include "Npc.h"
#include "Enemy.h"


void battle(Player& player) {
    Enemy e = generateRandomEnemy(player.getLevel());
    e.addDropItem(Item("Big Sword", "WEAPON", "STR", true, 15, 100));
    e.addDropItem(Item("Dragon Chestplate", "CHESTPLATE", "DEX", true, 15, 80));
    e.addDropItem(Item("HP", "POTION", "REV", false, 20, 5));
    
    while (player.isAlive() && e.isAlive()) {
        std::cout << "---------------------";
        std::cout << "\n1) Normal Attack";
        std::cout << "\n2) Use Potion\n";

        int choice;
        std::cout << "\nMake a choice: ";
        std::cin >> choice;

        if (choice >= 1 && choice <= 2);
        else {
            std::cout << "Your choice cannot be lower than 1 or higher than 2." << "\n";
            return;
        }

        if (choice == 1)
        {
            std::cout << "-Player dealt " << player.getAttack() << " damage to enemy" << "\n";
            e.takeDamage(player.getAttack());
            std::cout << "-Enemy's new health value: " << e.getHp() << "\n";
        }
        else {
            player.usePotion();
        }

        if (e.isAlive())
        {
            std::cout << "-Enemy dealt " << e.getAttack() - player.getDefense() << " damage to player" << "\n";
            player.takeDamage(e.getAttack());
            std::cout << "-Player's new health value: " << player.getHp() << "\n";

            if (!player.isAlive()) {
                std::cout << "\nYou were defeated by " << e.getName() << "\n";
                return;
            }
        }
        else {
            e.defeat(player);
        }
    }
}


void equipFlow(Player& player) {
    Inventory& inv = player.getInventory();

    inv.showItems();

    std::cout << "\nWhich item do you want to choose? (enter number, 0 = cancel): ";
    int choice;
    std::cin >> choice;

    const auto& items = inv.getItems();
    if (choice > 0 && choice <= items.size()) { 
        Item* item = items[choice - 1]; 

        if (item && item->getCanBeEquipped()) {
            player.equipItem(item);
            std::cout << item->getName() << "\nequipped!\n";
        }
        else {
            std::cout << item->getName() << "\ncannot be equipped.\n";
        }

    }
    else {
        std::cout << "Invalid selection!\n";
    }
}


int main() {
    std::string name;
    std::cout << "Welcome my rpg game enter a name: " << std::endl;
    std::cin >> name;
    Player player(name);
    player.showStats();
    
    Shop swordShop({
    new Item("Big Sword", "WEAPON", "STR", true, 15, 100),
    new Item("Dragon Twice Knife", "WEAPON","STR", true, 12, 200)
        });

    Shop armorShop({
        new Item("Dragon Chestplate", "CHESTPLATE", "DEX", true, 15, 80),
        new Item("Dragon Helmet", "HELMET", "DEX", true, 8, 60),
        new Item("Dragon Shield", "SHIELD", "DEX", true, 10, 70),
        new Item("Dragon Sandals", "SHOUSE", "DEX", true, 8, 50)
        });

    Shop potionShop({
        new Item("HP", "POTION", "REV", false, 20, 5),
        new Item("SP", "POTION", "REV", false, 15, 5)
        });

    Location location1("Reborn Village");
    Location location2("Poison Ivy Forest");
    
    location1.addNPC(Npc("Healer Aunt"));
    location1.addNPC(Npc("Sword Shop", &swordShop));
    location1.addNPC(Npc("Armor Shop", &armorShop));
    location1.addNPC(Npc("Potion Shop", &potionShop));

    Location* currentLocation = &location1;

    while (true && player.isAlive())
    {
        std::cout << "\n=== " << currentLocation->getName() << " ===\n";
        std::cout << "1) Show Npc's\n";
        std::cout << "2) Show Inventory\n";
        std::cout << "3) My Coin\n";
        std::cout << "4) Change Location\n";
        std::cout << "5) Equipped Items\n";
        std::cout << "6) Show Stats\n";
        std::cout << "0) Quit\n";

        int choice;
        std::cout << "Choice: ";
        std::cin >> choice;

        switch (choice) {
            case 0:
                std::cout << "Game Is Closed.\n";
                return 0;
            case 1: {
                auto& npcs = currentLocation->getNpcs();
                std::cout << "== NPC's ==\n";
               
                for (size_t i = 0; i < npcs.size(); i++)
                {
                    std::cout << i << ". " << npcs[i].getName() << "\n";
                }

                int npcChoice;
                std::cout << "Choice A Npc: ";
                std::cin >> npcChoice;

                if (npcChoice >= 0 && npcChoice < (int)npcs.size())
                {
                    Npc& npc = npcs[npcChoice];

                    if (npc.hasShop())
                    {
                        Shop* shop = npc.getShop();
                        shop->showItems();

                        int itemChoice;
                        std::cout << "The item number you want to purchase (-1 for cancellation): ";
                        std::cin >> itemChoice;

                        if (itemChoice >= 0 && itemChoice < shop->size())
                        {
                            if (itemChoice >= 0 && itemChoice < (int)shop->size())
                            {
                                player.buyItem(shop->getItem(itemChoice));
                            }
                        }
                    }
                    else {
                        std::cout << npc.getName() << " Not A Shop.\n";
                    }

                }
                else {
                    std::cout << "Invalid selection!\n";
                }

                break;
            }
            case 2:
                equipFlow(player);
                break;
            case 3:
                std::cout << "My Coin: " << player.getCoin() << "\n";
                break;
            case 4: {
                std::cout << "Location's\n";
                std::cout << "1) " << location1.getName() << "\n";
                std::cout << "2) " << location2.getName() << "\n";
                int locChoice;
                std::cout << "Choice a location\n";
                std::cin >> locChoice;
                if (locChoice == 1) currentLocation = &location1;
                else if (locChoice == 2) {
                    currentLocation = &location2;
                    battle(player);
                }
                break;
            }
            case 5:
                player.showEquippedItem();
                break;
            case 6:
                player.showStats();
                break;
        }
        
    }

    return 0;
}
