#include <UnitTest++/UnitTest++.h>
#include "../include/ClientDB.h"
#include "../include/Authenticator.h"
#include "../include/VectorProcessor.h"
#include "../include/UserInterface.h"
#include "../include/Logger.h"
#include <fstream>
#include <vector>
#include <cstdio>
#include <stdexcept>

/**
 * @brief Набор тестов для модуля ClientDB.
 */
SUITE(ClientDBTest) {
    struct DBFixture {
        DBFixture() {
            std::ofstream f("test_auth.txt");
            f << "user:P@ssW0rd\nadmin:12345\n";
        }
        ~DBFixture() { std::remove("test_auth.txt"); }
    };

    // 1.1 LoadAndCheck (позитивный): загрузка базы и поиск пользователей
    TEST_FIXTURE(DBFixture, LoadAndCheck) {
        ClientDB db;
        db.load("test_auth.txt");
        CHECK(db.userExists("user"));      // 1.3 поиск существующего (user)
        CHECK(db.userExists("admin"));     // 1.3 поиск существующего (admin)
        CHECK(!db.userExists("unknown"));  // 1.4 поиск несуществующего
    }

    // 1.2 LoadNotFound (негативный): файл не существует - std::runtime_error
    TEST(LoadNotFound) {
        ClientDB db;
        CHECK_THROW(db.load("not_found.txt"), std::runtime_error);
    }

    // 1.5 GetPassword (позитивный): верный логин - пароль
    // 1.6 GetPassword (негативный): неверный логин - пустая строка
    TEST_FIXTURE(DBFixture, GetPassword) {
        ClientDB db;
        db.load("test_auth.txt");
        CHECK_EQUAL("P@ssW0rd", db.getPassword("user"));  // 1.5
        CHECK_EQUAL("12345", db.getPassword("admin"));    // 1.5 (admin)
        CHECK_EQUAL("", db.getPassword("unknown"));       // 1.6
    }
}

/**
 * @brief Набор тестов для модуля Authenticator.
 */
SUITE(AuthenticatorTest) {
    const std::string SALT = "AF95CC0F68EA56A3";
    const std::string PASS = "P@ssW0rd";
    const std::string HASH = "18bebc2104544c09833b986e09d7cb299ccaba7bad0419d6365027a3";

    // 2.1 ComputeHash (позитивный): корректные данные
    TEST(ComputeHash) {
        std::string computed = Authenticator::computeSHA224Hash(SALT, PASS);
        CHECK_EQUAL(HASH, computed);
    }

    // 2.2 VerifyHashSuccess (позитивный): верный пароль
    TEST(VerifyHashSuccess) {
        CHECK(Authenticator::verifyHash(SALT, PASS, HASH));
    }

    // 2.3 VerifyHashFailure (негативный): неверный пароль
    TEST(VerifyHashFailure) {
        CHECK(!Authenticator::verifyHash(SALT, "WrongPassword", HASH));
    }
}

/**
 * @brief Набор тестов для модуля VectorProcessor.
 */
SUITE(VectorProcessorTest) {
    // 3.1 Пустой вектор - 1.0
    TEST(EmptyVector) {
        std::vector<double> v = {};
        CHECK_EQUAL(1.0, VectorProcessor::multiply(v));
    }

    // 3.2 Один элемент - 5.5
    TEST(SingleElement) {
        std::vector<double> v = {5.5};
        CHECK_EQUAL(5.5, VectorProcessor::multiply(v));
    }

    // 3.3 Несколько элементов - 24.0
    TEST(MultipleElements) {
        std::vector<double> v = {2.0, 3.0, 4.0};
        CHECK_EQUAL(24.0, VectorProcessor::multiply(v));
    }

    // 3.4 Отрицательные числа → -6.0
    TEST(NegativeElements) {
        std::vector<double> v = {-2.0, 3.0};
        CHECK_EQUAL(-6.0, VectorProcessor::multiply(v));
    }
}

/**
 * @brief Набор тестов для модуля UserInterface.
 */
SUITE(UserInterfaceTest) {
    // 4.1 Запуск без параметров - false (вывод справки)
    TEST(HelpWithoutParams) {
        UserInterface ui;
        const char* argv[] = {"server"};
        CHECK(!ui.Parser(1, argv));
        CHECK(!ui.getDescription().empty());
    }

    // 4.2 Вызов справки (-h) - false (вывод справки)
    TEST(HelpFlag) {
        UserInterface ui;
        const char* argv[] = {"server", "-h"};
        CHECK(!ui.Parser(2, argv));
    }

    // 4.3 Кастомный порт и база - true, порт 12345, файл my_auth.txt
    TEST(CustomParams) {
        UserInterface ui;
        const char* argv[] = {"server", "-p", "12345", "-a", "my_auth.txt"};
        CHECK(ui.Parser(5, argv));
        CHECK_EQUAL(12345, ui.getParams().port);
        CHECK_EQUAL("my_auth.txt", ui.getParams().authFile);
    }
}

/**
 * @brief Набор тестов для модуля Logger.
 */
SUITE(LoggerTest) {
    // 5.1 Создание файла и запись INFO
    TEST(LogCreationAndWriting) {
        std::string testLogFile = "test_server.log";
        std::remove(testLogFile.c_str());

        {
            Logger logger(testLogFile);
            logger.log("Тестовое сообщение", 0);
        }

        std::ifstream f(testLogFile);
        CHECK(f.is_open());

        std::string line;
        std::getline(f, line);
        CHECK(line.find("[INFO]") != std::string::npos);
        CHECK(line.find("Тестовое сообщение") != std::string::npos);

        f.close();
        std::remove(testLogFile.c_str());
    }

    // 5.2 Запись WARNING (некритический уровень, без завершения программы)
    TEST(LogWarning) {
        std::string testLogFile = "test_server_warning.log";
        std::remove(testLogFile.c_str());

        {
            Logger logger(testLogFile);
            logger.log("Предупреждение", 1);
        }

        std::ifstream f(testLogFile);
        CHECK(f.is_open());

        std::string line;
        std::getline(f, line);
        CHECK(line.find("[WARNING]") != std::string::npos);
        CHECK(line.find("Предупреждение") != std::string::npos);

        f.close();
        std::remove(testLogFile.c_str());
    }
}

/**
 * @brief Точка входа: запуск всех тестов UnitTest++.
 * @return Код возврата (0 при успехе).
 */
int main() {
    return UnitTest::RunAllTests();
}
