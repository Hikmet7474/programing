#ifndef WEB_SERVER_HPP
#define WEB_SERVER_HPP

#include <string>
#include <map>
#include <memory>
#include "ILogger.hpp"

// Паттерн Singleton для налаштувань сервера
class ServerConfig {
public:
    static ServerConfig& getInstance() {
        static ServerConfig instance;
        return instance;
    }
    int port = 8080;
    std::string serverName = "SOLID Warehouse Web Portal";
private:
    ServerConfig() {}
};

// Інтерфейс для генерації HTML-сторінок (SOLID: Open/Closed)
class IPageRenderer {
public:
    virtual ~IPageRenderer() = default;
    virtual std::string render() = 0;
};

// Конкретна сторінка: Анкета вибору знижки
class SurveyPage : public IPageRenderer {
public:
    std::string render() override {
        return "<html><body>"
               "<h1>Вітаємо у системі SOLID Warehouse!</h1>"
               "<p>Виберіть тип вашого замовлення для розрахунку:</p>"
               "<form action='/calculate' method='get'>"
               "<select name='discount'>"
               "  <option value='black_friday'>Чорна П'ятниця (50%)</option>"
               "  <option value='vip'>VIP Клієнт (15%)</option>"
               "  <option value='bulk'>Оптове замовлення (20%)</option>"
               "</select><br><br>"
               "Введіть суму: <input type='number' name='amount' value='1000'><br><br>"
               "<input type='submit' value='Розрахувати'>"
               "</form></body></html>";
    }
};

#endif