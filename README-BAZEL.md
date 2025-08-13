# 🚀 Parallel Build C++ с Bazel

Этот проект демонстрирует **массово-параллельную сборку** C++ кода с использованием **Bazel** - современной системы сборки от Google.

## 🎯 **Что демонстрирует проект:**

1. **⚡ Массово-параллельная сборка** - 1000+ библиотек одновременно
2. **🔄 Incremental builds** - пересборка только измененных частей
3. **📦 Dependency caching** - умное кэширование зависимостей
4. **🧵 True parallelism** - параллельная сборка на уровне графа зависимостей
5. **🎯 Hermetic builds** - воспроизводимые сборки

## 📋 **Содержание**

- [Установка Bazel](#установка-bazel)
- [Быстрый старт](#быстрый-старт)
- [Демонстрация параллельной сборки](#демонстрация-параллельной-сборки)
- [Сравнение с CMake](#сравнение-с-cmake)
- [Настройки производительности](#настройки-производительности)
- [Мониторинг и профилирование](#мониторинг-и-профилирование)

## 🔧 **Установка Bazel**

### **Windows:**
```powershell
# Через Chocolatey
choco install bazel

# Или скачать с официального сайта
# https://bazel.build/install/windows
```

### **Linux:**
```bash
# Ubuntu/Debian
curl -fsSL https://bazel.build/bazel-release.pub.gpg | gpg --dearmor > bazel.gpg
sudo mv bazel.gpg /etc/apt/trusted.gpg.d/
echo "deb [arch=amd64] https://storage.googleapis.com/bazel-apt stable jdk1.8" | sudo tee /etc/apt/sources.list.d/bazel.list
sudo apt update && sudo apt install bazel
```

### **macOS:**
```bash
# Через Homebrew
brew install bazel

# Или через MacPorts
sudo port install bazel
```

## 🚀 **Быстрый старт**

### **1. Проверка установки:**
```bash
bazel --version
```

### **2. Первая сборка:**
```bash
# Сборка всех библиотек калькуляторов
bazel build //libraries:calculator_libs

# Сборка демо приложения
bazel build //:parallel_build_demo

# Сборка всех целей
bazel build //...
```

### **3. Запуск тестов:**
```bash
# Тестирование всех библиотек
bazel test //libraries:calculator_libs_test

# Запуск бенчмарка
bazel run //:build_benchmark
```

## 🎯 **Демонстрация параллельной сборки**

### **Запуск полной демонстрации:**
```bash
python3 scripts/demo_parallel_build.py
```

### **Что покажет демонстрация:**

1. **🏗️ CMake сборка** - традиционный подход
2. **🚀 Bazel сборка** - современный подход
3. **🔥 Холодный старт** - первая сборка
4. **🔥 Горячий старт** - сборка с кэшем
5. **🔄 Инкрементальная сборка** - после изменений
6. **📊 Отчет производительности** - сравнение подходов

### **Ручная демонстрация:**

#### **Шаг 1: Холодный старт**
```bash
# Очищаем кэш
bazel clean --expunge

# Первая сборка (медленная)
time bazel build //libraries:calculator_libs --jobs=16
```

#### **Шаг 2: Горячий старт**
```bash
# Вторая сборка (быстрая благодаря кэшу)
time bazel build //libraries:calculator_libs --jobs=16
```

#### **Шаг 3: Инкрементальная сборка**
```bash
# Изменяем одну библиотеку
echo "// Изменение" >> libraries/calculator_1/src/calculator.cpp

# Сборка только измененной части
time bazel build //libraries:calculator_libs --jobs=16
```

## 📊 **Сравнение с CMake**

| Аспект | CMake | Bazel |
|--------|-------|-------|
| **Параллелизация** | ⚠️ Ограниченная | ✅ Истинная |
| **Кэширование** | ⚠️ Базовое | ✅ Продвинутое |
| **Incremental builds** | ⚠️ Частично | ✅ Полностью |
| **Dependency graph** | ❌ Нет | ✅ Автоматический |
| **Remote caching** | ❌ Нет | ✅ Встроенный |
| **Reproducibility** | ⚠️ Частично | ✅ Полная |

## ⚡ **Настройки производительности**

### **.bazelrc оптимизации:**
```bash
# Параллельная сборка
build --jobs=16
build --local_cpu_resources=16
build --local_ram_resources=8192

# Кэширование
build --disk_cache=~/.cache/bazel-disk-cache
build --repository_cache=~/.cache/bazel-repository-cache

# Оптимизации компилятора
build --cxxopt=-O2
build --cxxopt=-march=native
```

### **Команды для максимальной производительности:**
```bash
# Сборка с максимальным параллелизмом
bazel build //... --jobs=$(nproc) --local_cpu_resources=$(nproc)

# Сборка с профилированием
bazel build //... --profile=build-profile.json

# Сборка с детальным выводом
bazel build //... --verbose_failures --experimental_ui
```

## 📈 **Мониторинг и профилирование**

### **Анализ зависимостей:**
```bash
# Граф зависимостей
bazel query --output=graph //libraries:calculator_libs | dot -Tpng > deps.png

# Анализ целей
bazel query --output=location //libraries:calculator_libs

# Статистика кэша
bazel info
```

### **Профилирование сборки:**
```bash
# Создание профиля
bazel build //... --profile=build-profile.json

# Анализ профиля
bazel analyze-profile build-profile.json

# Визуализация (требует Chrome)
bazel analyze-profile build-profile.json --html
```

### **Мониторинг производительности:**
```bash
# Время сборки
time bazel build //libraries:calculator_libs

# Статистика кэша
bazel info --show_make_env

# Анализ памяти
bazel build //... --memory_profile=memory.log
```

## 🔍 **Продвинутые возможности**

### **Remote execution:**
```bash
# Настройка удаленного выполнения
build --remote_executor=grpc://localhost:8980
build --remote_cache=grpc://localhost:8980
```

### **Distributed caching:**
```bash
# Настройка распределенного кэша
build --remote_cache=grpc://cache-server:8980
build --experimental_remote_downloader
```

### **Custom toolchains:**
```bash
# Использование кастомных тулчейнов
build --extra_toolchains=//toolchains:custom_cc_toolchain
```

## 🧪 **Тестирование и бенчмарки**

### **Запуск тестов:**
```bash
# Все тесты
bazel test //...

# Конкретный тест
bazel test //libraries:calculator_libs_test

# Тесты с параллельным выполнением
bazel test //... --jobs=16
```

### **Бенчмарки производительности:**
```bash
# Бенчмарк сборки
bazel run //:build_benchmark

# Бенчмарк компиляции
bazel run //libraries:compilation_benchmark
```

## 🚨 **Устранение неполадок**

### **Частые проблемы:**

#### **1. Ошибки кэша:**
```bash
# Очистка кэша
bazel clean --expunge

# Проверка кэша
bazel info
```

#### **2. Проблемы с зависимостями:**
```bash
# Обновление зависимостей
bazel sync --configure

# Проверка зависимостей
bazel query --output=location //...
```

#### **3. Проблемы с памятью:**
```bash
# Уменьшение параллелизма
bazel build //... --jobs=8 --local_ram_resources=4096

# Очистка памяти
bazel clean
```

## 📚 **Дополнительные ресурсы**

- [Bazel Documentation](https://bazel.build/docs)
- [Bazel C++ Rules](https://bazel.build/reference/be/c-cpp)
- [Bazel Performance](https://bazel.build/performance)
- [Bazel Remote Execution](https://bazel.build/remote-execution)

## 🤝 **Поддержка**

При возникновении проблем:
1. Проверьте версию Bazel: `bazel --version`
2. Очистите кэш: `bazel clean --expunge`
3. Запустите демонстрацию: `python3 scripts/demo_parallel_build.py`
4. Создайте issue в репозитории

## 🎉 **Результат**

После настройки Bazel ваш проект будет демонстрировать:
- **🚀 Истинную массово-параллельную сборку**
- **⚡ Быстрое инкрементальное обновление**
- **📦 Эффективное кэширование**
- **🎯 Воспроизводимые сборки**
- **📊 Измеримую производительность**

**Bazel превратит ваш проект в настоящее демо параллельной сборки!** 🎯
