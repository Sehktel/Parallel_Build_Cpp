// =============================================================================
// parallel_build.h - Основная библиотека для массово-параллельной сборки
// =============================================================================

#pragma once

#include <vector>
#include <string>
#include <chrono>
#include <memory>

namespace parallel_build {

// Структура для метрик сборки
struct BuildMetrics {
    std::chrono::milliseconds total_time;
    std::chrono::milliseconds compilation_time;
    std::chrono::milliseconds linking_time;
    size_t files_compiled;
    size_t libraries_built;
    size_t cache_hits;
    size_t cache_misses;
    double cpu_utilization;
    double memory_usage_mb;
};

// Класс для управления параллельной сборкой
class ParallelBuildManager {
public:
    ParallelBuildManager(size_t max_jobs = 16);
    ~ParallelBuildManager();

    // Настройка параметров сборки
    void set_max_jobs(size_t max_jobs);
    void set_cache_enabled(bool enabled);
    void set_verbose_output(bool verbose);

    // Запуск сборки
    bool build_libraries(const std::vector<std::string>& library_paths);
    bool build_targets(const std::vector<std::string>& target_paths);
    bool build_all();

    // Получение метрик
    BuildMetrics get_build_metrics() const;
    void reset_metrics();

    // Статистика
    size_t get_total_libraries() const;
    size_t get_built_libraries() const;
    size_t get_cached_libraries() const;

private:
    class Impl;
    std::unique_ptr<Impl> pImpl;
};

// Утилиты для работы с библиотеками
namespace utils {

// Генерация списка библиотек
std::vector<std::string> generate_library_list(size_t count, const std::string& prefix = "calculator_");

// Проверка зависимостей
bool check_dependencies(const std::vector<std::string>& libraries);

// Очистка кэша
void clear_cache();
void clear_build_artifacts();

// Анализ производительности
double calculate_build_speedup(const BuildMetrics& current, const BuildMetrics& baseline);
std::string format_duration(std::chrono::milliseconds duration);

} // namespace utils

} // namespace parallel_build
