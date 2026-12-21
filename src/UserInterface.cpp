#include "UserInterface.h"
#include <sstream>
#include <iostream>

/**
 * @brief Конструктор, создающий парсер.
 */
UserInterface::UserInterface() : desc("Allowed options") {
    desc.add_options()
        ("help,h", "Show help")
        ("auth,a", po::value<std::string>(&params.authFile)->default_value("/etc/vcalc.conf"), "Auth DB file")
        ("log,l", po::value<std::string>(&params.logFile)->default_value("/var/log/vcalc.log"), "Log file")
        ("port,p", po::value<uint16_t>(&params.port)->default_value(33333), "Server port");
}

/**
 * @brief Выполняет разбор аргументов.
 * @param argc Количество аргументов.
 * @param argv Массив аргументов.
 * @return true если разбор успешен, false если запрошена справка.
 */
bool UserInterface::Parser(int argc, const char** argv) {
    if (argc <= 1) {
        return false;
    }

    po::store(po::parse_command_line(argc, argv, desc), vm);
    
    if (vm.count("help")) {
        return false;
    }
    
    po::notify(vm);
    return true;
}

/**
 * @brief Возвращает строку с описанием параметров (справку).
 * @return Строка со списком опций.
 */
std::string UserInterface::getDescription() {
    std::ostringstream ss;
    ss << desc;
    return ss.str();
}
