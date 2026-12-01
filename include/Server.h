#pragma once
#include "ClientDB.h"
#include "Authenticator.h"
#include "VectorProcessor.h"
#include "Logger.h"
#include "UserInterface.h"

/**
 * @brief Главный класс сервера.
 * 
 * Управляет подключениями, аутентификацией и обработкой векторов.
 */
class Server {
private:
    uint16_t port;           ///< Порт сервера
    int serverSocket;        ///< Серверный сокет
    ClientDB clientDB;       ///< База клиентов
    Logger logger;           ///< Журнал

    /**
     * @brief Обрабатывает одного клиента.
     * @param clientSocket Сокет клиента.
     */
    void handleClient(int clientSocket);

public:
    /// @brief Конструктор, инициализирующий порт и журнал.
    Server();

    /**
     * @brief Запускает сервер.
     * @param argc Количество аргументов.
     * @param argv Массив аргументов.
     */
    void start(int argc, const char** argv);
};
