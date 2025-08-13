// =============================================================================
// build_benchmark.cpp - Бенчмарк для измерения производительности сборки
// =============================================================================

#include <iostream>
#include <chrono>
#include <vector>
#include <thread>
#include <future>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <fstream>
#include <sstream>

// Структура для результатов бенчмарка
struct BenchmarkResult {
    std::string name;
    std::chrono::microseconds duration;
    size_t libraries_processed;
    double throughput; // библиотек в секунду
    size_t memory_usage_mb;
    double cpu_utilization;
};

// Класс для проведения бенчмарков
class BuildBenchmark {
public:
    BuildBenchmark(size_t num_libraries = 1000) 
        : num_libraries_(num_libraries) {}
    
    // Бенчмарк последовательной сборки
    BenchmarkResult benchmark_sequential() {
        std::cout << "🐌 Запуск бенчмарка последовательной сборки..." << std::endl;
        
        auto start = std::chrono::high_resolution_clock::now();
        auto start_memory = get_memory_usage();
        
        // Имитируем последовательную сборку
        for (size_t i = 0; i < num_libraries_; ++i) {
            simulate_library_build(i);
            if (i % 100 == 0) {
                std::cout << "   Прогресс: " << i << "/" << num_libraries_ << std::endl;
            }
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto end_memory = get_memory_usage();
        
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        auto memory_usage = end_memory - start_memory;
        
        return {
            "Последовательная сборка",
            duration,
            num_libraries_,
            static_cast<double>(num_libraries_) / (duration.count() / 1000000.0),
            memory_usage,
            100.0 // 100% CPU в последовательном режиме
        };
    }
    
    // Бенчмарк параллельной сборки
    BenchmarkResult benchmark_parallel(size_t num_jobs) {
        std::cout << "🚀 Запуск бенчмарка параллельной сборки (" << num_jobs << " потоков)..." << std::endl;
        
        auto start = std::chrono::high_resolution_clock::now();
        auto start_memory = get_memory_usage();
        
        // Имитируем параллельную сборку
        std::vector<std::future<void>> futures;
        
        for (size_t i = 0; i < num_libraries_; i += num_jobs) {
            size_t batch_size = std::min(num_jobs, num_libraries_ - i);
            
            for (size_t j = 0; j < batch_size; ++j) {
                size_t lib_index = i + j;
                futures.emplace_back(std::async(std::launch::async, [this, lib_index]() {
                    simulate_library_build(lib_index);
                }));
            }
            
            // Ждем завершения текущего батча
            for (auto& future : futures) {
                future.wait();
            }
            futures.clear();
            
            if (i % 100 == 0) {
                std::cout << "   Прогресс: " << i << "/" << num_libraries_ << std::endl;
            }
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto end_memory = get_memory_usage();
        
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        auto memory_usage = end_memory - start_memory;
        
        return {
            "Параллельная сборка (" + std::to_string(num_jobs) + " потоков)",
            duration,
            num_libraries_,
            static_cast<double>(num_libraries_) / (duration.count() / 1000000.0),
            memory_usage,
            static_cast<double>(num_jobs) / std::thread::hardware_concurrency() * 100.0
        };
    }
    
    // Бенчмарк с кэшированием
    BenchmarkResult benchmark_with_cache(size_t cache_hit_rate = 80) {
        std::cout << "📦 Запуск бенчмарка с кэшированием (" << cache_hit_rate << "% кэш-хитов)..." << std::endl;
        
        auto start = std::chrono::high_resolution_clock::now();
        auto start_memory = get_memory_usage();
        
        size_t cache_hits = 0;
        size_t cache_misses = 0;
        
        for (size_t i = 0; i < num_libraries_; ++i) {
            bool is_cache_hit = (i % 100) < cache_hit_rate;
            
            if (is_cache_hit) {
                // Кэш-хит - быстро
                std::this_thread::sleep_for(std::chrono::microseconds(100));
                cache_hits++;
            } else {
                // Кэш-мисс - медленно
                simulate_library_build(i);
                cache_misses++;
            }
            
            if (i % 100 == 0) {
                std::cout << "   Прогресс: " << i << "/" << num_libraries_ << std::endl;
            }
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto end_memory = get_memory_usage();
        
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        auto memory_usage = end_memory - start_memory;
        
        return {
            "Сборка с кэшированием (" + std::to_string(cache_hit_rate) + "% кэш-хитов)",
            duration,
            num_libraries_,
            static_cast<double>(num_libraries_) / (duration.count() / 1000000.0),
            memory_usage,
            50.0 // Средняя загрузка CPU
        };
    }
    
    // Запуск всех бенчмарков
    std::vector<BenchmarkResult> run_all_benchmarks() {
        std::cout << "🎯 ЗАПУСК ВСЕХ БЕНЧМАРКОВ" << std::endl;
        std::cout << "=" << std::string(50, '=') << std::endl;
        std::cout << "Количество библиотек: " << num_libraries_ << std::endl;
        std::cout << "Аппаратные потоки: " << std::thread::hardware_concurrency() << std::endl;
        std::cout << std::endl;
        
        std::vector<BenchmarkResult> results;
        
        // Последовательная сборка
        results.push_back(benchmark_sequential());
        
        // Параллельная сборка с разным количеством потоков
        std::vector<size_t> job_counts = {2, 4, 8, 16, 32};
        for (size_t jobs : job_counts) {
            if (jobs <= std::thread::hardware_concurrency() * 2) { // Не превышаем разумные пределы
                results.push_back(benchmark_parallel(jobs));
            }
        }
        
        // Сборка с кэшированием
        results.push_back(benchmark_with_cache(80));
        results.push_back(benchmark_with_cache(95));
        
        return results;
    }
    
    // Вывод результатов
    void print_results(const std::vector<BenchmarkResult>& results) {
        std::cout << "\n📊 РЕЗУЛЬТАТЫ БЕНЧМАРКОВ" << std::endl;
        std::cout << "=" << std::string(80, '=') << std::endl;
        
        std::cout << std::left << std::setw(35) << "Название"
                  << std::setw(15) << "Время (мкс)"
                  << std::setw(15) << "Библиотеки"
                  << std::setw(15) << "Пропускная способность"
                  << std::setw(15) << "Память (MB)"
                  << std::setw(15) << "CPU (%)" << std::endl;
        
        std::cout << std::string(80, '-') << std::endl;
        
        for (const auto& result : results) {
            std::cout << std::left << std::setw(35) << result.name
                      << std::setw(15) << result.duration.count()
                      << std::setw(15) << result.libraries_processed
                      << std::setw(15) << std::fixed << std::setprecision(2) << result.throughput
                      << std::setw(15) << result.memory_usage_mb
                      << std::setw(15) << std::fixed << std::setprecision(1) << result.cpu_utilization << std::endl;
        }
        
        // Анализ производительности
        analyze_performance(results);
    }
    
    // Сохранение результатов в файл
    void save_results(const std::vector<BenchmarkResult>& results, const std::string& filename) {
        std::ofstream file(filename);
        if (file.is_open()) {
            file << "Название,Время (мкс),Библиотеки,Пропускная способность,Память (MB),CPU (%)" << std::endl;
            
            for (const auto& result : results) {
                file << result.name << ","
                     << result.duration.count() << ","
                     << result.libraries_processed << ","
                     << std::fixed << std::setprecision(2) << result.throughput << ","
                     << result.memory_usage_mb << ","
                     << std::fixed << std::setprecision(1) << result.cpu_utilization << std::endl;
            }
            
            file.close();
            std::cout << "\n💾 Результаты сохранены в: " << filename << std::endl;
        }
    }
    
private:
    size_t num_libraries_;
    
    // Имитация сборки библиотеки
    void simulate_library_build(size_t lib_index) {
        // Имитируем время компиляции (зависит от индекса библиотеки)
        size_t compile_time_ms = 5 + (lib_index % 15);
        std::this_thread::sleep_for(std::chrono::milliseconds(compile_time_ms));
    }
    
    // Получение использования памяти (упрощенная версия)
    size_t get_memory_usage() {
        // В реальной реализации здесь был бы вызов системных API
        // Для демонстрации возвращаем случайное значение
        static size_t memory = 100;
        memory += (rand() % 10);
        return memory;
    }
    
    // Анализ производительности
    void analyze_performance(const std::vector<BenchmarkResult>& results) {
        if (results.size() < 2) return;
        
        std::cout << "\n📈 АНАЛИЗ ПРОИЗВОДИТЕЛЬНОСТИ" << std::endl;
        std::cout << "=" << std::string(50, '=') << std::endl;
        
        // Находим лучший результат
        auto best_result = std::min_element(results.begin(), results.end(),
            [](const BenchmarkResult& a, const BenchmarkResult& b) {
                return a.duration < b.duration;
            });
        
        // Находим базовый результат (последовательная сборка)
        auto base_result = std::find_if(results.begin(), results.end(),
            [](const BenchmarkResult& r) {
                return r.name.find("Последовательная") != std::string::npos;
            });
        
        if (best_result != results.end() && base_result != results.end()) {
            double speedup = static_cast<double>(base_result->duration.count()) / best_result->duration.count();
            
            std::cout << "🏆 Лучший результат: " << best_result->name << std::endl;
            std::cout << "   Время: " << best_result->duration.count() << " мкс" << std::endl;
            std::cout << "   Пропускная способность: " << std::fixed << std::setprecision(2) 
                      << best_result->throughput << " библиотек/сек" << std::endl;
            
            std::cout << "\n⚡ Ускорение:" << std::endl;
            std::cout << "   Базовый (последовательный): " << base_result->duration.count() << " мкс" << std::endl;
            std::cout << "   Лучший: " << best_result->duration.count() << " мкс" << std::endl;
            std::cout << "   Ускорение: " << std::fixed << std::setprecision(2) << speedup << "x" << std::endl;
        }
        
        // Рекомендации
        std::cout << "\n💡 РЕКОМЕНДАЦИИ:" << std::endl;
        if (best_result->name.find("Параллельная") != std::string::npos) {
            std::cout << "   ✅ Используйте параллельную сборку для максимальной производительности" << std::endl;
        }
        if (best_result->name.find("кэшированием") != std::string::npos) {
            std::cout << "   ✅ Включите кэширование для повторных сборок" << std::endl;
        }
        std::cout << "   🎯 Оптимальное количество потоков: " << std::thread::hardware_concurrency() << std::endl;
    }
};

int main() {
    std::cout << "🎯 БЕНЧМАРК ПРОИЗВОДИТЕЛЬНОСТИ СБОРКИ" << std::endl;
    std::cout << "Проект: Parallel Build C++ с Bazel" << std::endl;
    std::cout << "=" << std::string(60, '=') << std::endl;
    
    try {
        // Создаем и запускаем бенчмарк
        BuildBenchmark benchmark(1000); // 1000 библиотек
        
        auto results = benchmark.run_all_benchmarks();
        
        // Выводим результаты
        benchmark.print_results(results);
        
        // Сохраняем результаты
        benchmark.save_results(results, "build_benchmark_results.csv");
        
        std::cout << "\n🎉 Бенчмарк завершен успешно!" << std::endl;
        std::cout << "Результаты показывают эффективность различных стратегий сборки!" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Ошибка в бенчмарке: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "❌ Неизвестная ошибка в бенчмарке" << std::endl;
        return 1;
    }
    
    return 0;
}
