// =============================================================================
// build_performance_test.cpp - Тесты производительности сборки
// =============================================================================

#include <gtest/gtest.h>
#include <chrono>
#include <thread>
#include <vector>
#include <algorithm>
#include <numeric>

// Имитируем тестирование производительности сборки
class BuildPerformanceTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Инициализация тестовых данных
        test_libraries_.resize(100);
        std::iota(test_libraries_.begin(), test_libraries_.end(), 1);
    }

    void TearDown() override {
        test_libraries_.clear();
    }

    std::vector<int> test_libraries_;
};

// Тест параллельной сборки
TEST_F(BuildPerformanceTest, ParallelBuildPerformance) {
    const size_t num_libraries = test_libraries_.size();
    const size_t max_jobs = 16;
    
    auto start = std::chrono::high_resolution_clock::now();
    
    // Имитируем параллельную сборку
    std::vector<std::thread> workers;
    std::vector<std::chrono::microseconds> build_times(num_libraries);
    
    for (size_t i = 0; i < num_libraries; i += max_jobs) {
        size_t batch_size = std::min(max_jobs, num_libraries - i);
        
        for (size_t j = 0; j < batch_size; ++j) {
            size_t lib_index = i + j;
            workers.emplace_back([&, lib_index]() {
                auto lib_start = std::chrono::high_resolution_clock::now();
                
                // Имитируем время компиляции библиотеки
                std::this_thread::sleep_for(std::chrono::milliseconds(10 + (lib_index % 20)));
                
                auto lib_end = std::chrono::high_resolution_clock::now();
                build_times[lib_index] = std::chrono::duration_cast<std::chrono::microseconds>(lib_end - lib_start);
            });
        }
        
        // Ждем завершения текущего батча
        for (auto& worker : workers) {
            worker.join();
        }
        workers.clear();
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto total_time = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    // Проверяем результаты
    EXPECT_GT(num_libraries, 0);
    EXPECT_GT(total_time.count(), 0);
    
    // Вычисляем статистику
    auto total_build_time = std::accumulate(build_times.begin(), build_times.end(), 
                                          std::chrono::microseconds(0));
    auto avg_build_time = total_build_time.count() / num_libraries;
    
    std::cout << "📊 Результаты теста параллельной сборки:" << std::endl;
    std::cout << "   Всего библиотек: " << num_libraries << std::endl;
    std::cout << "   Общее время: " << total_time.count() << " мкс" << std::endl;
    std::cout << "   Среднее время сборки: " << avg_build_time << " мкс" << std::endl;
    std::cout << "   Максимальное время: " << 
        std::max_element(build_times.begin(), build_times.end())->count() << " мкс" << std::endl;
}

// Тест последовательной сборки для сравнения
TEST_F(BuildPerformanceTest, SequentialBuildPerformance) {
    const size_t num_libraries = test_libraries_.size();
    
    auto start = std::chrono::high_resolution_clock::now();
    
    // Имитируем последовательную сборку
    std::vector<std::chrono::microseconds> build_times(num_libraries);
    
    for (size_t i = 0; i < num_libraries; ++i) {
        auto lib_start = std::chrono::high_resolution_clock::now();
        
        // Имитируем время компиляции библиотеки
        std::this_thread::sleep_for(std::chrono::milliseconds(10 + (i % 20)));
        
        auto lib_end = std::chrono::high_resolution_clock::now();
        build_times[i] = std::chrono::duration_cast<std::chrono::microseconds>(lib_end - lib_start);
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto total_time = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    // Проверяем результаты
    EXPECT_GT(num_libraries, 0);
    EXPECT_GT(total_time.count(), 0);
    
    std::cout << "📊 Результаты теста последовательной сборки:" << std::endl;
    std::cout << "   Всего библиотек: " << num_libraries << std::endl;
    std::cout << "   Общее время: " << total_time.count() << " мкс" << std::endl;
}

// Тест кэширования
TEST_F(BuildPerformanceTest, CachePerformance) {
    const size_t num_libraries = 50;
    const size_t cache_hit_rate = 80; // 80% кэш-хитов
    
    auto start = std::chrono::high_resolution_clock::now();
    
    size_t cache_hits = 0;
    size_t cache_misses = 0;
    
    for (size_t i = 0; i < num_libraries; ++i) {
        bool is_cache_hit = (i % 100) < cache_hit_rate;
        
        if (is_cache_hit) {
            // Кэш-хит - быстро
            std::this_thread::sleep_for(std::chrono::microseconds(100));
            cache_hits++;
        } else {
            // Кэш-мисс - медленно
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            cache_misses++;
        }
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto total_time = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    
    // Проверяем результаты
    EXPECT_EQ(cache_hits + cache_misses, num_libraries);
    EXPECT_GT(total_time.count(), 0);
    
    double actual_hit_rate = (static_cast<double>(cache_hits) / num_libraries) * 100;
    
    std::cout << "📊 Результаты теста кэширования:" << std::endl;
    std::cout << "   Всего библиотек: " << num_libraries << std::endl;
    std::cout << "   Кэш-хиты: " << cache_hits << " (" << actual_hit_rate << "%)" << std::endl;
    std::cout << "   Кэш-миссы: " << cache_misses << std::endl;
    std::cout << "   Общее время: " << total_time.count() << " мкс" << std::endl;
}

// Тест масштабируемости
TEST_F(BuildPerformanceTest, ScalabilityTest) {
    std::vector<size_t> job_counts = {1, 2, 4, 8, 16, 32};
    std::vector<std::chrono::microseconds> build_times;
    
    for (size_t jobs : job_counts) {
        auto start = std::chrono::high_resolution_clock::now();
        
        // Имитируем сборку с разным количеством потоков
        std::vector<std::thread> workers;
        const size_t num_libraries = 100;
        
        for (size_t i = 0; i < num_libraries; i += jobs) {
            size_t batch_size = std::min(jobs, num_libraries - i);
            
            for (size_t j = 0; j < batch_size; ++j) {
                workers.emplace_back([]() {
                    std::this_thread::sleep_for(std::chrono::milliseconds(5));
                });
            }
            
            for (auto& worker : workers) {
                worker.join();
            }
            workers.clear();
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        build_times.push_back(std::chrono::duration_cast<std::chrono::microseconds>(end - start));
    }
    
    // Проверяем результаты
    EXPECT_EQ(build_times.size(), job_counts.size());
    
    std::cout << "📊 Результаты теста масштабируемости:" << std::endl;
    for (size_t i = 0; i < job_counts.size(); ++i) {
        std::cout << "   " << job_counts[i] << " потоков: " << build_times[i].count() << " мкс" << std::endl;
    }
    
    // Проверяем, что больше потоков = быстрее (в разумных пределах)
    for (size_t i = 1; i < build_times.size() - 1; ++i) {
        if (job_counts[i] <= 16) { // До 16 потоков должно быть быстрее
            EXPECT_LE(build_times[i].count(), build_times[i-1].count() * 1.2); // +20% допуск
        }
    }
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    
    std::cout << "🧪 ЗАПУСК ТЕСТОВ ПРОИЗВОДИТЕЛЬНОСТИ СБОРКИ" << std::endl;
    std::cout << "=" << std::string(50, '=') << std::endl;
    
    int result = RUN_ALL_TESTS();
    
    std::cout << "\n🎉 Тесты завершены!" << std::endl;
    return result;
}
