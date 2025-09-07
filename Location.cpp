#include "Location.h";
#include "Npc.h";
#include <iostream>
#include <vector>

Location::Location(const std::string& name) : name(name) {}

std::vector<Npc>& Location::getNpcs() {
    return npcs;
}

void Location::addNPC(const Npc& npc) { npcs.push_back(npc); }

void Location::showInfo() const {
    std::cout << "You are in: " << name << "\nNPCs:\n";
    if (npcs.empty()) { std::cout << "- (none)\n"; return; }
    for (const auto& n : npcs) std::cout << "- " << n.getName() << "\n";
}
