#ifndef ILOGGER_HPP
#define ILOGGER_HPP
#include <string>
#include <iostream>

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void logInfo(const std::string& msg) = 0;
    virtual void logError(const std::string& msg) = 0;
};

class ConsoleLogger : public ILogger {
public:
    void logInfo(const std::string& msg) override {
        std::cout << "[SYSTEM-INFO]: " << msg << std::endl;
    }
    void logError(const std::string& msg) override {
        std::cerr << "[SYSTEM-ERROR]: " << msg << std::endl;
    }
};
#endif