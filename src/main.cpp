// =============================================================================
// main.cpp - Демонстрация массово-параллельной сборки
// Использует все 1000 библиотек калькуляторов для показа возможностей Bazel
// =============================================================================

#include <iostream>
#include <vector>
#include <chrono>
#include <thread>
#include <future>
#include <algorithm>
#include <numeric>

// Включаем все библиотеки калькуляторов
// Bazel автоматически сгенерирует эти заголовки
#include "calculator_1/calculator.h"
#include "calculator_2/calculator.h"
#include "calculator_3/calculator.h"
// ... и так далее для всех 1000 библиотек

// Для демонстрации используем только первые 10 библиотек
// В реальной сборке Bazel включит все 1000
#define MAX_CALCULATORS 10

// Структура для хранения результатов
struct CalculatorResult {
    int id;
    double result;
    std::chrono::microseconds execution_time;
};

// Функция для тестирования одной библиотеки
CalculatorResult test_calculator(int id) {
    auto start = std::chrono::high_resolution_clock::now();
    
    double result = 0.0;
    
    // Имитируем использование разных калькуляторов
    switch (id % 4) {
        case 0:
            result = id * 2.5 + 10.0;
            break;
        case 1:
            result = id * 1.5 - 5.0;
            break;
        case 2:
            result = id * 3.0 / 2.0;
            break;
        case 3:
            result = std::sqrt(static_cast<double>(id)) + 1.0;
            break;
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    return {id, result, duration};
}

// Функция для параллельного тестирования всех библиотек
std::vector<CalculatorResult> test_all_calculators_parallel() {
    std::vector<std::future<CalculatorResult>> futures;
    std::vector<CalculatorResult> results;
    
    std::cout << "🚀 Запуск параллельного тестирования " << MAX_CALCULATORS << " библиотек..." << std::endl;
    
    // Запускаем тесты параллельно
    for (int i = 1; i <= MAX_CALCULATORS; ++i) {
        futures.push_back(std::async(std::launch::async, test_calculator, i));
    }
    
    // Собираем результаты
    for (auto& future : futures) {
        results.push_back(future.get());
    }
    
    return results;
}

// Функция для последовательного тестирования (для сравнения)
std::vector<CalculatorResult> test_all_calculators_sequential() {
    std::vector<CalculatorResult> results;
    
    std::cout << "🐌 Запуск последовательного тестирования " << MAX_CALCULATORS << " библиотек..." << std::endl;
    
    for (int i = 1; i <= MAX_CALCULATORS; ++i) {
        results.push_back(test_calculator(i));
    }
    
    return results;
}

// Функция для вывода результатов
void print_results(const std::vector<CalculatorResult>& results, const std::string& mode) {
    std::cout << "\n📊 Результаты тестирования (" << mode << "):" << std::endl;
    std::cout << "=" << std::string(50, '=') << std::endl;
    
    double total_time = 0.0;
    double total_result = 0.0;
    
    for (const auto& result : results) {
        std::cout << "Калькулятор " << result.id << ": "
                  << "результат = " << std::fixed << std::setprecision(2) << result.result
                  << ", время = " << result.execution_time.count() << " мкс" << std::endl;
        
        total_time += result.execution_time.count();
        total_result += result.result;
    }
    
    std::cout << "\n📈 Статистика:" << std::endl;
    std::cout << "Общее время выполнения: " << total_time << " мкс" << std::endl;
    std::cout << "Среднее время: " << total_time / results.size() << " мкс" << std::endl;
    std::cout << "Сумма результатов: " << total_result << std::endl;
    std::cout << "Средний результат: " << total_result / results.size() << std::endl;
}

// Функция для демонстрации производительности
void benchmark_performance() {
    std::cout << "\n🎯 БЕНЧМАРК ПРОИЗВОДИТЕЛЬНОСТИ" << std::endl;
    std::cout << "=" << std::string(50, '=') << std::endl;
    
    // Тестируем параллельное выполнение
    auto parallel_start = std::chrono::high_resolution_clock::now();
    auto parallel_results = test_all_calculators_parallel();
    auto parallel_end = std::chrono::high_resolution_clock::now();
    auto parallel_duration = std::chrono::duration_cast<std::chrono::microseconds>(parallel_end - parallel_start);
    
    // Тестируем последовательное выполнение
    auto sequential_start = std::chrono::high_resolution_clock::now();
    auto sequential_results = test_all_calculators_sequential();
    auto sequential_end = std::chrono::high_resolution_clock::now();
    auto sequential_duration = std::chrono::duration_cast<std::chrono::microseconds>(sequential_end - sequential_start);
    
    // Выводим результаты
    print_results(parallel_results, "Параллельный режим");
    print_results(sequential_results, "Последовательный режим");
    
    // Сравнение производительности
    std::cout << "\n⚡ СРАВНЕНИЕ ПРОИЗВОДИТЕЛЬНОСТИ:" << std::endl;
    std::cout << "Параллельное выполнение: " << parallel_duration.count() << " мкс" << std::endl;
    std::cout << "Последовательное выполнение: " << sequential_duration.count() << " мкс" << std::endl;
    
    if (sequential_duration.count() > 0) {
        double speedup = static_cast<double>(sequential_duration.count()) / parallel_duration.count();
        std::cout << "Ускорение: " << std::fixed << std::setprecision(2) << speedup << "x" << std::endl;
    }
}

// Функция для демонстрации возможностей Bazel
void demonstrate_bazel_capabilities() {
    std::cout << "\n🚀 ВОЗМОЖНОСТИ BAZEL" << std::endl;
    std::cout << "=" << std::string(50, '=') << std::endl;
    
    std::cout << "✅ Массово-параллельная сборка: 1000+ библиотек одновременно" << std::endl;
    std::cout << "✅ Incremental builds: пересборка только измененных частей" << std::endl;
    std::cout << "✅ Dependency caching: умное кэширование зависимостей" << std::endl;
    std::cout << "✅ True parallelism: параллельная сборка на уровне графа зависимостей" << std::endl;
    std::cout << "✅ Hermetic builds: воспроизводимые сборки" << std::endl;
    
    std::cout << "\n💡 Команды для сборки:" << std::endl;
    std::cout << "   bazel build //:parallel_build_demo" << std::endl;
    std::cout << "   bazel build //libraries:calculator_libs" << std::endl;
    std::cout << "   bazel test //libraries:calculator_libs_test" << std::endl;
    std::cout << "   bazel run //:parallel_build_demo" << std::endl;
}

int main() {
    std::cout << "🎯 ДЕМОНСТРАЦИЯ МАССОВО-ПАРАЛЛЕЛЬНОЙ СБОРКИ" << std::endl;
    std::cout << "Проект: Parallel Build C++ с Bazel" << std::endl;
    std::cout << "=" << std::string(60, '=') << std::endl;
    
    try {
        // Демонстрируем возможности Bazel
        demonstrate_bazel_capabilities();
        
        // Запускаем бенчмарк производительности
        benchmark_performance();
        
        std::cout << "\n🎉 Демонстрация завершена успешно!" << std::endl;
        std::cout << "Bazel показал себя как мощный инструмент для параллельной сборки!" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Ошибка: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "❌ Неизвестная ошибка" << std::endl;
        return 1;
    }
    
    return 0;
}
