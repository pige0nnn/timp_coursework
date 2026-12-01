#pragma once
#include <string>
#include <fstream>
#include <mutex>

/**
 * @brief Класс для ведения журнала работы сервера.
 * 
 * Записывает сообщения с указанием даты, времени и критичности (ТЗ п. 4.2.6).
 */
class Logger {
private:
    std::ofstream logFile; ///< Поток для записи в файл
    std::mutex mtx;        ///< Мьютекс для потокобезопасности

public:
    /**
     * @brief Конструктор, открывающий файл журнала.
     * @param filename Путь к файлу журнала.
     */
    Logger(const std::string& filename);

    /// @brief Деструктор, закрывающий файл.
    ~Logger();

    /**
     * @brief Записывает сообщение в журнал.
     * @param message Текст сообщения.
     * @param severity Уровень важности (0 - INFO, 1 - WARNING, 2 - CRITICAL).
     */
    void log(const std::string& message, int severity);
};
