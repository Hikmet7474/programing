#ifndef IDEPENDENCIES_HPP
#define IDEPENDENCIES_HPP

#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include <algorithm>
#include <iomanip>

// 1. Спочатку структура даних
struct OrderData {
    std::string customerName;
    std::string productName;
    double amount;
};

// 2. Базові інтерфейси (ILogger потрібен для БД)
class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void logInfo(const std::string& msg) = 0;
};

// 3. Інтерфейси сповіщень
class INotificationObserver {
public:
    virtual ~INotificationObserver() = default;
    virtual void update(const std::string& message) = 0;
};

// 4. Інтерфейс та реалізація бази даних
class IOrderRepository {
public:
    virtual ~IOrderRepository() = default;
    virtual void add(const OrderData& order) = 0;
    virtual std::vector<OrderData> fetchAll() const = 0;
};

class OrderDatabase : public IOrderRepository {
private:
    std::vector<OrderData> _storage;
    std::shared_ptr<ILogger> _logger;

public:
    OrderDatabase(std::shared_ptr<ILogger> logger) : _logger(logger) {}

    void add(const OrderData& order) override {
        _storage.push_back(order);
        if (_logger) _logger->logInfo("БД: Записано клієнта " + order.customerName);
    }

    std::vector<OrderData> fetchAll() const override {
        return _storage;
    }
};

// 5. Конкретні реалізації логерів та сповіщень
class ConsoleLogger : public ILogger {
public:
    void logInfo(const std::string& msg) override {
        std::cout << "[INFO]: " << msg << std::endl;
    }
};

class SMSNotifier : public INotificationObserver {
public:
    void update(const std::string& message) override {
        std::cout << "[SMS SENT]: " << message << std::endl;
    }
};

class EmailNotifier : public INotificationObserver {
public:
    void update(const std::string& message) override {
        std::cout << "[EMAIL SENT]: " << message << std::endl;
    }
};

#endif