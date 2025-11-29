#include "factory.h"
#include <sstream>
#include <stdexcept>

std::unique_ptr<NPC> NPCFactory::createNPC(const std::string& type, 
                                          const std::string& name, 
                                          double x, double y) {
    if (x < 0 || x > 500 || y < 0 || y > 500) {
        throw std::invalid_argument("Coordinates must be between 0 and 500");
    }
    
    if (type == "Robber") {
        return std::make_unique<Robber>(name, x, y);
    } else if (type == "Knight") {
        return std::make_unique<Knight>(name, x, y);
    } else if (type == "Dragon") {
        return std::make_unique<Dragon>(name, x, y);
    }
    throw std::invalid_argument("Unknown NPC type: " + type);
}

std::unique_ptr<NPC> NPCFactory::loadFromString(const std::string& data) {
    std::istringstream iss(data);
    std::string type, name;
    double x, y;
    
    if (!(iss >> type >> name >> x >> y)) {
        throw std::invalid_argument("Invalid NPC data format");
    }
    
    return createNPC(type, name, x, y);
}

std::string NPCFactory::saveToString(const NPC& npc) {
    std::ostringstream oss;
    oss << npc.getType() << " " << npc.getName() << " " 
        << npc.getX() << " " << npc.getY();
    return oss.str();
}