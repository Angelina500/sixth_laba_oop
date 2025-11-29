#ifndef DUNGEON_EDITOR_H
#define DUNGEON_EDITOR_H

#include "npc.h"
#include "observer.h"
#include <vector>
#include <memory>

class DungeonEditor : public Subject {
private:
    std::vector<std::unique_ptr<NPC>> npcs;
    
public:
    void addNPC(std::unique_ptr<NPC> npc);
    void saveToFile(const std::string& filename);
    void loadFromFile(const std::string& filename);
    void printNPCs();
    void battleMode(double range);
    
    const std::vector<std::unique_ptr<NPC>>& getNPCs() const { return npcs; }
};

#endif