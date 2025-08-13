# Parallel Build Test Project

Этот проект создан для тестирования систем параллельной сборки C++ с использованием ccache и sccache.

## Структура проекта

```
Parallel_Build_Cpp/
├── CMakeLists.txt              # Корневой CMake файл
├── scripts/                    # Скрипты для генерации
│   ├── generate_libraries.py   # Генерация C++ библиотек
│   └── generate_k8s.py        # Генерация K8s манифестов
├── templates/                  # Шаблоны для генерации
│   ├── library_template/      # Шаблон C++ библиотеки
│   └── k8s/                   # Шаблоны K8s манифестов
└── libraries/                 # Сгенерированные библиотеки
```

## Требования

- CMake 3.15+
- C++17 совместимый компилятор
- Python 3.6+
- ccache или sccache (опционально)
- Kubernetes кластер (для деплоя)

## Использование

### 1. Генерация библиотек

```bash
python scripts/generate_libraries.py
```

Это создаст 1000 библиотек в директории `libraries/`. Каждая библиотека реализует простую операцию сложения с уникальным числом.

### 2. Сборка проекта

```bash
mkdir build && cd build
cmake ..
cmake --build . -j8  # Используйте больше потоков для ускорения сборки
```

### 3. Использование ccache/sccache

Проект автоматически определяет наличие ccache или sccache и использует их если они установлены.

Для установки:
- ccache: `sudo apt install ccache` (Linux) или `brew install ccache` (macOS)
- sccache: `cargo install sccache`

### 4. Генерация Kubernetes манифестов

```bash
python scripts/generate_k8s.py
```

Это создаст 1000 манифестов в директории `k8s_manifests/`. Каждый манифест создает отдельный namespace с deployment и service.

### 5. Деплой в Kubernetes

```bash
kubectl apply -f k8s_manifests/
```

## Производительность

Для максимальной производительности сборки:

1. Используйте ccache или sccache
2. Увеличьте количество потоков сборки (-j флаг)
3. Используйте быстрый SSD
4. Настройте размер кэша ccache/sccache

## Лицензия

MIT
