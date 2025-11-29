#include "dungeon_editor.h"
#include "observer.h"
#include "factory.h"
#include <iostream>
#include <memory>

int main() {
    DungeonEditor editor;
    
    auto consoleObserver = std::make_shared<ConsoleObserver>();
    auto fileObserver = std::make_shared<FileObserver>();
    
    editor.addObserver(consoleObserver);
    editor.addObserver(fileObserver);
    
    editor.addNPC(NPCFactory::createNPC("Robber", "Bandit1", 100, 200));
    editor.addNPC(NPCFactory::createNPC("Knight", "SirArthur", 150, 250));
    editor.addNPC(NPCFactory::createNPC("Dragon", "Smaug", 300, 400));
    editor.addNPC(NPCFactory::createNPC("Robber", "Thief", 120, 180));
    editor.addNPC(NPCFactory::createNPC("Knight", "Lancelot", 140, 220));
    
    std::cout << "NPCs in dungeon:" << std::endl;
    editor.printNPCs();
    
    editor.saveToFile("dungeon.txt");
    
    std::cout << "\nStarting battle mode..." << std::endl;
    editor.battleMode(150.0);
    
    std::cout << "\nRemaining NPCs after battle:" << std::endl;
    editor.printNPCs();
    
    return 0;
}