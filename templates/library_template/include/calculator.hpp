#pragma once

namespace calc {

/**
 * @brief Класс калькулятора с одной операцией сложения
 * @note Шаблонный класс будет модифицирован для каждой библиотеки
 */
class Calculator {
public:
    /**
     * @brief Выполняет операцию сложения с предопределенным числом
     * @param value Входное значение
     * @return Результат сложения
     */
    static int add(int value);
}; // class Calculator

} // namespace calc
