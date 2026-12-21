#include "VectorProcessor.h"

/**
 * @brief Вычисляет произведение элементов вектора.
 * @param vec Вектор чисел типа double.
 * @return Произведение элементов (1.0 для пустого вектора).
 */
double VectorProcessor::multiply(const std::vector<double>& vec) {
    if (vec.empty()) return 1.0;
    
    double result = 1.0;
    for (double val : vec) {
        result *= val;
    }
    return result;
}
