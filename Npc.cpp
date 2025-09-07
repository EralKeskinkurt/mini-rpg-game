#include "Npc.h";
#include "Shop.h";

#include <iostream>

Npc::Npc(const std::string& name) : name(name) {};
Npc::Npc(const std::string& name, Shop* shop) : name(name), shop(shop) {};
