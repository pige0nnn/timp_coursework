#include "Server.h"
#include <iostream>

/**
 * @brief Точка входа программы.
 * @param argc Количество аргументов командной строки.
 * @param argv Массив аргументов командной строки.
 * @return Код возврата (0 при успехе, 1 при исключении).
 */
int main(int argc, const char** argv) {
    try {
        Server server;
        server.start(argc, argv);
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
