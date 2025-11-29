#include "observer.h"
#include <iostream>
#include <fstream>

void Subject::addObserver(std::shared_ptr<Observer> observer) {
    observers.push_back(observer);
}

void Subject::removeObserver(std::shared_ptr<Observer> observer) {
    for (auto it = observers.begin(); it != observers.end(); ++it) {
        if (it->get() == observer.get()) {
            observers.erase(it);
            break;
        }
    }
}

void Subject::notify(const std::string& message) {
    for (auto& observer : observers) {
        observer->update(message);
    }
}

void FileObserver::update(const std::string& message) {
    std::ofstream file("log.txt", std::ios::app);
    if (file.is_open()) {
        file << message << std::endl;
        file.close();
    }
}

void ConsoleObserver::update(const std::string& message) {
    std::cout << message << std::endl;
}