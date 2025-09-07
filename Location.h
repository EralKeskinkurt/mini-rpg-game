#ifndef LOCATION_H
#define LOCATION_H

#include <vector>
#include "Npc.h";

class Location {
private:
    std::string name;
    std::vector<Npc> npcs;

public:
    Location(const std::string& name);

    std::vector<Npc>& getNpcs();
    
    void addNPC(const Npc& npc);
    void showInfo() const;

    const std::string& getName() const { return name; };
};

#endif