#include "../include/IDependencies.hpp"

int main() {
    // Створюємо логер
    auto logger = std::make_shared<ConsoleLogger>();
    logger->logInfo("Система управління базою даних активована.");

    // Створюємо базу даних (Dependency Injection)
    auto db = std::make_shared<OrderDatabase>(logger);

    // Додаємо адекватні дані
    db->add({"Артем Волков", "iPhone 15 Pro", 48000.0});
    db->add({"Олена Зоря", "MacBook Air M2", 55000.0});
    db->add({"Віктор Гірський", "AirPods Pro", 9500.0});

    // Красивий вивід таблиці
    std::cout << "\n" << std::setfill('=') << std::setw(60) << "" << std::endl;
    std::cout << "           ПІДСУМКОВИЙ ЗВІТ БАЗИ ДАНИХ             " << std::endl;
    std::cout << std::setfill('=') << std::setw(60) << "" << std::setfill(' ') << std::endl;

    std::cout << std::left << std::setw(20) << "КЛІЄНТ" 
              << std::setw(20) << "ТОВАР" 
              << "ЦІНА" << std::endl;
    std::cout << std::setfill('-') << std::setw(60) << "" << std::setfill(' ') << std::endl;

    for (const auto& o : db->fetchAll()) {
        std::cout << std::left << std::setw(20) << o.customerName 
                  << std::setw(20) << o.productName 
                  << std::fixed << std::setprecision(2) << o.amount << " грн" << std::endl;
    }

    // Сповіщення
    auto sms = std::make_shared<SMSNotifier>();
    sms->update("Звіт успішно сформовано для " + std::to_string(db->fetchAll().size()) + " клієнтів.");

    return 0;
}