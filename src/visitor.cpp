#include "visitor.h"
#include <cmath>
#include <random>

bool BattleVisitor::canFight(NPC* other) {
    if (!currentNPC || !other) return false;
    
    double dx = currentNPC->getX() - other->getX();
    double dy = currentNPC->getY() - other->getY();
    double distance = std::sqrt(dx*dx + dy*dy);
    
    return distance <= range;
}

void BattleVisitor::fight(NPC* other) {
    if (!currentNPC || !other) return;
    other->accept(*this);
}

void BattleVisitor::visit(Robber& robber) {
    if (!currentNPC) return;
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);
    
    std::string currentType = currentNPC->getType();
    
    if (currentType == "Knight") {
        killedNPCs.push_back(&robber);
    } else if (currentType == "Dragon") {
        killedNPCs.push_back(&robber);
    } else if (currentType == "Robber") {
        if (dis(gen) > 0.5) {
            killedNPCs.push_back(&robber);
        } else {
            killedNPCs.push_back(currentNPC);
        }
    }
}

void BattleVisitor::visit(Knight& knight) {
    if (!currentNPC) return;
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);
    
    std::string currentType = currentNPC->getType();
    
    if (currentType == "Dragon") {
        killedNPCs.push_back(&knight);
    } else if (currentType == "Robber") {
        killedNPCs.push_back(currentNPC);
    } else if (currentType == "Knight") {
        if (dis(gen) > 0.5) {
            killedNPCs.push_back(&knight);
        } else {
            killedNPCs.push_back(currentNPC);
        }
    }
}

void BattleVisitor::visit(Dragon& dragon) {
    if (!currentNPC) return;
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);
    
    std::string currentType = currentNPC->getType();
    
    if (currentType == "Robber") {
        killedNPCs.push_back(currentNPC);
    } else if (currentType == "Knight") {
        killedNPCs.push_back(currentNPC);
    } else if (currentType == "Dragon") {
        if (dis(gen) > 0.5) {
            killedNPCs.push_back(&dragon);
        } else {
            killedNPCs.push_back(currentNPC);
        }
    }
}