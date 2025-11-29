#include "dungeon_editor.h"
#include "factory.h"
#include "visitor.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <cstddef>

void DungeonEditor::addNPC(std::unique_ptr<NPC> npc) {
    npcs.push_back(std::move(npc));
}

void DungeonEditor::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (file.is_open()) {
        for (const auto& npc : npcs) {
            file << NPCFactory::saveToString(*npc) << std::endl;
        }
        file.close();
    }
}

void DungeonEditor::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (file.is_open()) {
        npcs.clear();
        std::string line;
        while (std::getline(file, line)) {
            try {
                npcs.push_back(NPCFactory::loadFromString(line));
            } catch (const std::exception& e) {
                std::cerr << "Error loading NPC: " << e.what() << std::endl;
            }
        }
        file.close();
    }
}

void DungeonEditor::printNPCs() {
    for (const auto& npc : npcs) {
        std::cout << "Type: " << npc->getType() 
                  << ", Name: " << npc->getName()
                  << ", Position: (" << npc->getX() << ", " << npc->getY() << ")"
                  << std::endl;
    }
}

void DungeonEditor::battleMode(double range) {
    BattleVisitor visitor(range);
    std::vector<NPC*> killedNPCs;
    
    notify("=== BATTLE MODE START ===");
    notify("Battle range: " + std::to_string(range) + " meters");
    
    for (size_t i = 0; i < npcs.size(); ++i) {
        for (size_t j = i + 1; j < npcs.size(); ++j) {
            visitor.setCurrentNPC(npcs[i].get());
            
            if (visitor.canFight(npcs[j].get())) {
                visitor.clearKilledNPCs();
                visitor.fight(npcs[j].get());
                
                auto killed = visitor.getKilledNPCs();
                for (auto* npc : killed) {
                    if (npc == npcs[i].get()) {
                        notify(npcs[j]->getType() + " " + npcs[j]->getName() + 
                              " killed " + npcs[i]->getType() + " " + npcs[i]->getName());
                    } else if (npc == npcs[j].get()) {
                        notify(npcs[i]->getType() + " " + npcs[i]->getName() + 
                              " killed " + npcs[j]->getType() + " " + npcs[j]->getName());
                    }
                    killedNPCs.push_back(npc);
                }
            }
        }
    }
    
    npcs.erase(std::remove_if(npcs.begin(), npcs.end(),
        [&killedNPCs](const std::unique_ptr<NPC>& npc) {
            return std::find(killedNPCs.begin(), killedNPCs.end(), npc.get()) != killedNPCs.end();
        }), npcs.end());
    
    notify("Killed NPCs: " + std::to_string(killedNPCs.size()));
    notify("Remaining NPCs: " + std::to_string(npcs.size()));
    notify("=== BATTLE MODE END ===");
}