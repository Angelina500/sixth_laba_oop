#include "npc.h"
#include "visitor.h"

Robber::Robber(const std::string& name, double x, double y) {
    this->name = name;
    this->x = x;
    this->y = y;
}

void Robber::accept(NPCVisitor& visitor) {
    visitor.visit(*this);
}

Knight::Knight(const std::string& name, double x, double y) {
    this->name = name;
    this->x = x;
    this->y = y;
}

void Knight::accept(NPCVisitor& visitor) {
    visitor.visit(*this);
}

Dragon::Dragon(const std::string& name, double x, double y) {
    this->name = name;
    this->x = x;
    this->y = y;
}

void Dragon::accept(NPCVisitor& visitor) {
    visitor.visit(*this);
}