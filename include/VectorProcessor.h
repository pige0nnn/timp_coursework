#pragma once
#include <vector>

/**
 * @brief Класс для обработки числовых векторов.
 * 
 * Вычисляет произведение элементов вектора (ТЗ п. 4.2.1, 4.2.5).
 */
class VectorProcessor {
public:
    /**
     * @brief Вычисляет произведение элементов вектора.
     * @param vec Вектор чисел типа double.
     * @return Произведение элементов.
     */
    static double multiply(const std::vector<double>& vec);
};
