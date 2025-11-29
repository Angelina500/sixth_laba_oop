#ifndef NPC_H
#define NPC_H

#include <string>
#include <memory>

class NPCVisitor;

class NPC {
public:
    virtual ~NPC() = default;
    virtual void accept(NPCVisitor& visitor) = 0;
    virtual std::string getType() const = 0;
    virtual std::string getName() const = 0;
    virtual double getX() const = 0;
    virtual double getY() const = 0;
    
protected:
    std::string name;
    double x, y;
};

class Robber : public NPC {
public:
    Robber(const std::string& name, double x, double y);
    void accept(NPCVisitor& visitor) override;
    std::string getType() const override { return "Robber"; }
    std::string getName() const override { return name; }
    double getX() const override { return x; }
    double getY() const override { return y; }
};

class Knight : public NPC {
public:
    Knight(const std::string& name, double x, double y);
    void accept(NPCVisitor& visitor) override;
    std::string getType() const override { return "Knight"; }
    std::string getName() const override { return name; }
    double getX() const override { return x; }
    double getY() const override { return y; }
};

class Dragon : public NPC {
public:
    Dragon(const std::string& name, double x, double y);
    void accept(NPCVisitor& visitor) override;
    std::string getType() const override { return "Dragon"; }
    std::string getName() const override { return name; }
    double getX() const override { return x; }
    double getY() const override { return y; }
};

#endif