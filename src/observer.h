#ifndef OBSERVER_H
#define OBSERVER_H

#include <string>
#include <vector>
#include <memory>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const std::string& message) = 0;
};

class Subject {
private:
    std::vector<std::shared_ptr<Observer>> observers;
    
public:
    void addObserver(std::shared_ptr<Observer> observer);
    void removeObserver(std::shared_ptr<Observer> observer);
    void notify(const std::string& message);
};

class FileObserver : public Observer {
public:
    void update(const std::string& message) override;
};

class ConsoleObserver : public Observer {
public:
    void update(const std::string& message) override;
};

#endif