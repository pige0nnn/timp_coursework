#include "Server.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <vector>
#include <string>
#include <cctype>

/**
 * @brief Конструктор, инициализирующий порт и журнал.
 */
Server::Server() : port(33333), serverSocket(-1), logger("/var/log/vcalc.log") {}

/**
 * @brief Запускает сервер.
 * @param argc Количество аргументов.
 * @param argv Массив аргументов.
 */
void Server::start(int argc, const char** argv) {
    UserInterface ui;
    if (!ui.Parser(argc, argv)) {
        std::cout << ui.getDescription() << std::endl;
        return;
    }
    
    Params params = ui.getParams();
    port = params.port;
    
    clientDB.load(params.authFile);
    logger.log("Сервер запущен", 0);

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        logger.log("Ошибка создания сокета", 2);
        return;
    }

    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(serverSocket, (sockaddr*)&addr, sizeof(addr)) < 0) {
        logger.log("Ошибка bind", 2);
        close(serverSocket);
        return;
    }

    if (listen(serverSocket, 5) < 0) {
        logger.log("Ошибка listen", 2);
        close(serverSocket);
        return;
    }

    std::cout << "Сервер запущен на порту " << port << "..." << std::endl;

    while (true) {
        int clientSocket = accept(serverSocket, nullptr, nullptr);
        if (clientSocket < 0) continue;
        handleClient(clientSocket);
        close(clientSocket);
    }
}

/**
 * @brief Обрабатывает одного клиента.
 * @param clientSocket Сокет клиента.
 */
void Server::handleClient(int clientSocket) {
    char buffer[4096];
    ssize_t bytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    if (bytesRead <= 0) return;
    buffer[bytesRead] = '\0';
    std::string msg(buffer);

    while (!msg.empty() && (msg.back() == '\n' || msg.back() == '\r' || msg.back() == ' ')) {
        msg.pop_back();
    }

    if (msg.length() < 16 + 56) {
        logger.log("Ошибка: сообщение слишком короткое", 1);
        send(clientSocket, "ERR", 3, 0);
        return;
    }
    
    std::string login = msg.substr(0, msg.length() - 16 - 56);
    std::string salt16 = msg.substr(msg.length() - 16 - 56, 16);
    std::string hash = msg.substr(msg.length() - 56);

    if (salt16.length() != 16) {
        logger.log("Ошибка: неверная длина соли", 1);
        send(clientSocket, "ERR", 3, 0);
        return;
    }
    for (char c : salt16) {
        if (!isxdigit(c)) {
            logger.log("Ошибка: соль содержит недопустимые символы", 1);
            send(clientSocket, "ERR", 3, 0);
            return;
        }
    }

    if (!clientDB.userExists(login) || 
        !Authenticator::verifyHash(salt16, clientDB.getPassword(login), hash)) {
        logger.log("Ошибка аутентификации для " + login, 1);
        send(clientSocket, "ERR", 3, 0);
        return;
    }

    send(clientSocket, "OK", 2, 0);
    logger.log("Клиент " + login + " аутентифицирован", 0);

    uint32_t n = 0;
    if (recv(clientSocket, &n, sizeof(n), MSG_WAITALL) != sizeof(n)) return;

    for (uint32_t i = 0; i < n; ++i) {
        uint32_t s = 0;
        if (recv(clientSocket, &s, sizeof(s), MSG_WAITALL) != sizeof(s)) break;
        
        std::vector<double> vec(s);
        if (recv(clientSocket, vec.data(), s * sizeof(double), MSG_WAITALL) != (ssize_t)(s * sizeof(double))) break;
        
        double result = VectorProcessor::multiply(vec);
        send(clientSocket, &result, sizeof(result), 0);
    }
    
    logger.log("Сеанс завершён", 0);
}
