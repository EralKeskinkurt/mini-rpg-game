#ifndef NPC_H
#define NPC_H

#include <iostream>
#include <vector>
#include "Shop.h";

class Npc {
private:
	std::string name;
	Shop* shop;
public:
	Npc(const std::string& name);
	Npc(const std::string& name, Shop* shop);

	const std::string& getName() const { return name; };
	bool hasShop() const { return shop != nullptr; }
	Shop* getShop() const { return shop; }
};

#endif