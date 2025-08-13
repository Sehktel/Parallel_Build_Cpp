#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Демонстрация массово-параллельной сборки с Bazel
Показывает разницу между CMake и Bazel подходами
"""

import os
import sys
import time
import subprocess
import json
from pathlib import Path
from datetime import datetime

class ParallelBuildDemo:
    def __init__(self):
        self.project_root = Path(__file__).parent.parent
        self.results = {}
        
    def run_command(self, command, description):
        """Выполняет команду и измеряет время"""
        print(f"\n🔄 {description}")
        print(f"Команда: {command}")
        
        start_time = time.time()
        try:
            result = subprocess.run(
                command,
                shell=True,
                capture_output=True,
                text=True,
                cwd=self.project_root
            )
            end_time = time.time()
            
            duration = end_time - start_time
            success = result.returncode == 0
            
            print(f"✅ Время выполнения: {duration:.2f} секунд")
            print(f"Статус: {'Успех' if success else 'Ошибка'}")
            
            if not success:
                print(f"Ошибка: {result.stderr}")
            
            return {
                'success': success,
                'duration': duration,
                'stdout': result.stdout,
                'stderr': result.stderr
            }
            
        except Exception as e:
            print(f"❌ Ошибка выполнения: {e}")
            return {
                'success': False,
                'duration': 0,
                'error': str(e)
            }
    
    def demo_cmake_build(self):
        """Демонстрация сборки с CMake"""
        print("\n" + "="*60)
        print("🏗️ ДЕМОНСТРАЦИЯ СБОРКИ С CMAKE")
        print("="*60)
        
        # Очищаем предыдущую сборку
        self.run_command(
            "Remove-Item -Recurse -Force build -ErrorAction SilentlyContinue",
            "Очистка предыдущей сборки CMake"
        )
        
        # Создаем директорию сборки
        self.run_command(
            "New-Item -ItemType Directory -Force -Path build",
            "Создание директории сборки"
        )
        
        # Конфигурация CMake
        cmake_config = self.run_command(
            "cd build && cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_PARALLEL_LEVEL=8",
            "Конфигурация CMake с параллельной сборкой"
        )
        
        # Сборка CMake
        cmake_build = self.run_command(
            "cd build && cmake --build . --parallel 8",
            "Сборка CMake (8 потоков)"
        )
        
        self.results['cmake'] = {
            'config': cmake_config,
            'build': cmake_build
        }
    
    def demo_bazel_build(self):
        """Демонстрация сборки с Bazel"""
        print("\n" + "="*60)
        print("🚀 ДЕМОНСТРАЦИЯ СБОРКИ С BAZEL")
        print("="*60)
        
        # Очищаем кэш Bazel
        self.run_command(
            "bazel clean --expunge",
            "Очистка кэша Bazel"
        )
        
        # Первая сборка (холодный старт)
        print("\n🔥 ХОЛОДНЫЙ СТАРТ (первая сборка)")
        cold_build = self.run_command(
            "bazel build //libraries:calculator_libs --jobs=16",
            "Сборка 1000 библиотек калькуляторов (холодный старт)"
        )
        
        # Вторая сборка (горячий старт с кэшем)
        print("\n🔥 ГОРЯЧИЙ СТАРТ (с кэшем)")
        hot_build = self.run_command(
            "bazel build //libraries:calculator_libs --jobs=16",
            "Сборка 1000 библиотек калькуляторов (горячий старт)"
        )
        
        # Сборка с изменением одной библиотеки
        print("\n🔄 ИНКРЕМЕНТАЛЬНАЯ СБОРКА")
        self.run_command(
            "echo '// Изменение' >> libraries/calculator_1/src/calculator.cpp",
            "Изменение одной библиотеки"
        )
        
        incremental_build = self.run_command(
            "bazel build //libraries:calculator_libs --jobs=16",
            "Инкрементальная сборка после изменения"
        )
        
        # Сборка всех целей
        all_targets_build = self.run_command(
            "bazel build //... --jobs=16",
            "Сборка всех целей проекта"
        )
        
        self.results['bazel'] = {
            'cold_build': cold_build,
            'hot_build': hot_build,
            'incremental_build': incremental_build,
            'all_targets': all_targets_build
        }
    
    def demo_bazel_features(self):
        """Демонстрация возможностей Bazel"""
        print("\n" + "="*60)
        print("🎯 ДЕМОНСТРАЦИЯ ВОЗМОЖНОСТЕЙ BAZEL")
        print("="*60)
        
        # Анализ зависимостей
        self.run_command(
            "bazel query --output=location //libraries:calculator_libs",
            "Анализ зависимостей библиотек"
        )
        
        # Профилирование сборки
        self.run_command(
            "bazel build //libraries:calculator_libs --profile=build-profile.json",
            "Профилирование сборки"
        )
        
        # Параллельное тестирование
        self.run_command(
            "bazel test //libraries:calculator_libs_test --jobs=16",
            "Параллельное тестирование"
        )
        
        # Кэш статистика
        self.run_command(
            "bazel info",
            "Информация о кэше и настройках"
        )
    
    def generate_report(self):
        """Генерирует отчет о производительности"""
        print("\n" + "="*60)
        print("📊 ОТЧЕТ О ПРОИЗВОДИТЕЛЬНОСТИ")
        print("="*60)
        
        report = {
            'timestamp': datetime.now().isoformat(),
            'cmake': {
                'config_time': self.results.get('cmake', {}).get('config', {}).get('duration', 0),
                'build_time': self.results.get('cmake', {}).get('build', {}).get('duration', 0),
                'total_time': 0
            },
            'bazel': {
                'cold_build_time': self.results.get('bazel', {}).get('cold_build', {}).get('duration', 0),
                'hot_build_time': self.results.get('bazel', {}).get('hot_build', {}).get('duration', 0),
                'incremental_time': self.results.get('bazel', {}).get('incremental_build', {}).get('duration', 0),
                'speedup': 0
            }
        }
        
        # Вычисляем общее время
        report['cmake']['total_time'] = report['cmake']['config_time'] + report['cmake']['build_time']
        
        # Вычисляем ускорение
        if report['cmake']['total_time'] > 0:
            report['bazel']['speedup'] = report['cmake']['total_time'] / report['bazel']['hot_build_time']
        
        # Выводим результаты
        print(f"\n⏱️  ВРЕМЯ СБОРКИ:")
        print(f"   CMake (общее):     {report['cmake']['total_time']:.2f} сек")
        print(f"   Bazel (холодный):  {report['bazel']['cold_build_time']:.2f} сек")
        print(f"   Bazel (горячий):   {report['bazel']['hot_build_time']:.2f} сек")
        print(f"   Bazel (инкр.):     {report['bazel']['incremental_time']:.2f} сек")
        
        if report['bazel']['speedup'] > 0:
            print(f"\n🚀 УСКОРЕНИЕ:")
            print(f"   Bazel vs CMake:   {report['bazel']['speedup']:.2f}x")
        
        # Сохраняем отчет
        report_file = self.project_root / "build_performance_report.json"
        with open(report_file, 'w', encoding='utf-8') as f:
            json.dump(report, f, indent=2, ensure_ascii=False)
        
        print(f"\n📄 Отчет сохранен в: {report_file}")
        
        return report
    
    def run_demo(self):
        """Запускает полную демонстрацию"""
        print("🎯 ДЕМОНСТРАЦИЯ МАССОВО-ПАРАЛЛЕЛЬНОЙ СБОРКИ")
        print("Проект: Parallel Build C++")
        print("Сравнение: CMake vs Bazel")
        print("="*60)
        
        try:
            # Демонстрация CMake
            self.demo_cmake_build()
            
            # Демонстрация Bazel
            self.demo_bazel_build()
            
            # Демонстрация возможностей Bazel
            self.demo_bazel_features()
            
            # Генерация отчета
            report = self.generate_report()
            
            print("\n🎉 ДЕМОНСТРАЦИЯ ЗАВЕРШЕНА!")
            print("Bazel показал себя как мощный инструмент для параллельной сборки!")
            
        except KeyboardInterrupt:
            print("\n⚠️  Демонстрация прервана пользователем")
        except Exception as e:
            print(f"\n❌ Ошибка в демонстрации: {e}")
            sys.exit(1)

def main():
    demo = ParallelBuildDemo()
    demo.run_demo()

if __name__ == "__main__":
    main()
