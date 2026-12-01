#pragma once
#include <string>
#include <cstdint>
#include <boost/program_options.hpp>

namespace po = boost::program_options;

/**
 * @brief Структура для хранения параметров командной строки.
 */
struct Params {
    uint16_t port;          ///< Порт сервера
    std::string authFile;   ///< Файл базы клиентов
    std::string logFile;    ///< Файл журнала
};

/**
 * @brief Класс для парсинга аргументов командной строки.
 * 
 * Реализует интерфейс командной строки (ТЗ п. 4.2.6).
 */
class UserInterface {
private:
    po::options_description desc; ///< Описание параметров
    po::variables_map vm;         ///< Результаты парсинга
    Params params;                ///< Параметры

public:
    /// @brief Конструктор, создающий парсер.
    UserInterface();

    /**
     * @brief Выполняет разбор аргументов.
     * @param argc Количество аргументов.
     * @param argv Массив аргументов.
     * @return true если разбор успешен, false если запрошена справка.
     */
    bool Parser(int argc, const char** argv);

    /// @brief Возвращает строку с описанием параметров (справку).
    std::string getDescription();

    /// @brief Возвращает распарсенные параметры.
    Params getParams() { return params; }
};
