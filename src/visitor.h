#ifndef VISITOR_H
#define VISITOR_H

#include "npc.h"
#include <vector>

class NPCVisitor {
public:
    virtual ~NPCVisitor() = default;
    virtual void visit(Robber& robber) = 0;
    virtual void visit(Knight& knight) = 0;
    virtual void visit(Dragon& dragon) = 0;
};

class BattleVisitor : public NPCVisitor {
private:
    double range;
    NPC* currentNPC;
    std::vector<NPC*> killedNPCs;
    
public:
    BattleVisitor(double range) : range(range), currentNPC(nullptr) {}
    
    void setCurrentNPC(NPC* npc) { currentNPC = npc; }
    std::vector<NPC*> getKilledNPCs() { return killedNPCs; }
    void clearKilledNPCs() { killedNPCs.clear(); }
    
    bool canFight(NPC* other);
    void fight(NPC* other);
    
    void visit(Robber& robber) override;
    void visit(Knight& knight) override;
    void visit(Dragon& dragon) override;
};

#endif