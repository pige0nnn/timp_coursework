#pragma once
#include <string>

/**
 * @brief Класс для аутентификации клиентов.
 * 
 * Реализует хеширование SHA-224 (ТЗ п. 4.2.4).
 */
class Authenticator {
public:
    /**
     * @brief Вычисляет хеш SHA-224 от соли и пароля.
     * @param salt16 Соль (16 hex-символов).
     * @param password Пароль.
     * @return Хеш в hex-формате.
     */
    static std::string computeSHA224Hash(const std::string& salt16, const std::string& password);

    /**
     * @brief Проверяет хеш.
     * @param salt16 Соль.
     * @param password Пароль.
     * @param storedHash Хеш от клиента.
     * @return true если хеши совпадают, иначе false.
     */
    static bool verifyHash(const std::string& salt16, const std::string& password, const std::string& storedHash);
};
