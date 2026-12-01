#pragma once
#include <string>
#include <map>

/**
 * @brief Класс для работы с базой клиентов.
 * 
 * Загружает базу из файла и проверяет логины/пароли (ТЗ п. 4.2.2).
 */
class ClientDB {
private:
    std::map<std::string, std::string> users; ///< База логин:пароль

public:
    /**
     * @brief Загружает базу из файла.
     * @param filename Путь к файлу базы.
     * @throw std::runtime_error если файл не открывается.
     */
    void load(const std::string& filename);

    /**
     * @brief Проверяет наличие логина в базе.
     * @param login Логин для проверки.
     * @return true если логин найден, иначе false.
     */
    bool userExists(const std::string& login);

    /**
     * @brief Возвращает пароль по логину.
     * @param login Логин.
     * @return Пароль или пустая строка, если логина нет.
     */
    std::string getPassword(const std::string& login);
};
