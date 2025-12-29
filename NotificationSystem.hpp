#ifndef NOTIFICATION_SYSTEM_HPP
#define NOTIFICATION_SYSTEM_HPP

#include <vector>
#include <string>
#include <iostream>
#include <memory>
#include "ILogger.hpp"

// Абстрактний спостерігач (SOLID: Interface Segregation)
class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void update(const std::string& message) = 0;
    virtual std::string getObserverType() const = 0;
};

// Конкретний спостерігач 1: Адміністрація
class AdminObserver : public IObserver {
    std::shared_ptr<ILogger> logger;
public:
    AdminObserver(std::shared_ptr<ILogger> log) : logger(log) {}
    void update(const std::string& message) override {
        logger->logInfo("ADMIN RECEIVED: " + message);
    }
    std::string getObserverType() const override { return "Administrator"; }
};

// Конкретний спостерігач 2: Логістика
class LogisticsObserver : public IObserver {
public:
    void update(const std::string& message) override {
        std::cout << "[LOGISTICS DEPT]: Подія зафіксована - " << message << std::endl;
    }
    std::string getObserverType() const override { return "Logistics"; }
};

// Суб'єкт (Орган управління сповіщеннями)
class NotificationManager {
    std::vector<std::shared_ptr<IObserver>> observers;
public:
    void subscribe(std::shared_ptr<IObserver> observer) {
        observers.push_back(observer);
    }
    
    void notifyAll(const std::string& event) {
        for (const auto& obs : observers) {
            obs->update(event);
        }
    }
};

#endif