# =============================================================================
# Скрипт быстрого старта для проекта Parallel Build C++
# Проверяет все компоненты и запускает демонстрацию
# =============================================================================

param(
    [switch]$SkipInstall,
    [switch]$DemoOnly
)

Write-Host "🚀 БЫСТРЫЙ СТАРТ ПРОЕКТА PARALLEL BUILD C++" -ForegroundColor Green
Write-Host "=" * 60 -ForegroundColor Cyan

# Проверяем наличие Python
Write-Host "🔍 Проверка Python..." -ForegroundColor Yellow
try {
    $pythonVersion = python --version 2>&1
    if ($pythonVersion -like "*Python*") {
        Write-Host "✅ Python найден: $pythonVersion" -ForegroundColor Green
    } else {
        throw "Python не найден"
    }
} catch {
    Write-Host "❌ Python не найден. Установите Python 3.7+" -ForegroundColor Red
    Write-Host "💡 Скачайте с: https://www.python.org/downloads/" -ForegroundColor Yellow
    exit 1
}

# Проверяем наличие Bazel
Write-Host "🔍 Проверка Bazel..." -ForegroundColor Yellow
try {
    $bazelVersion = bazel --version 2>&1
    if ($bazelVersion -like "*bazel*") {
        Write-Host "✅ Bazel найден: $bazelVersion" -ForegroundColor Green
    } else {
        throw "Bazel не найден"
    }
} catch {
    if (-not $SkipInstall) {
        Write-Host "❌ Bazel не найден. Устанавливаем..." -ForegroundColor Red
        Write-Host "📦 Запуск установки Bazel..." -ForegroundColor Yellow
        
        try {
            & "$PSScriptRoot\install_bazel.ps1"
        } catch {
            Write-Host "❌ Ошибка установки Bazel: $($_.Exception.Message)" -ForegroundColor Red
            Write-Host "💡 Установите вручную: choco install bazel" -ForegroundColor Yellow
            exit 1
        }
    } else {
        Write-Host "❌ Bazel не найден. Используйте -SkipInstall для пропуска установки" -ForegroundColor Red
        exit 1
    }
}

# Проверяем структуру проекта
Write-Host "🔍 Проверка структуры проекта..." -ForegroundColor Yellow
$requiredDirs = @("src", "include", "tests", "benchmarks", "libraries", "templates")
$requiredFiles = @("WORKSPACE", "BUILD.bazel", ".bazelrc", "src/main.cpp")

$allGood = $true

foreach ($dir in $requiredDirs) {
    if (Test-Path $dir) {
        Write-Host "✅ Директория $dir найдена" -ForegroundColor Green
    } else {
        Write-Host "❌ Директория $dir не найдена" -ForegroundColor Red
        $allGood = $false
    }
}

foreach ($file in $requiredFiles) {
    if (Test-Path $file) {
        Write-Host "✅ Файл $file найден" -ForegroundColor Green
    } else {
        Write-Host "❌ Файл $file не найден" -ForegroundColor Red
        $allGood = $false
    }
}

if (-not $allGood) {
    Write-Host "❌ Некоторые компоненты проекта отсутствуют" -ForegroundColor Red
    Write-Host "💡 Проверьте, что проект полностью склонирован" -ForegroundColor Yellow
    exit 1
}

# Проверяем наличие сгенерированных библиотек
Write-Host "🔍 Проверка сгенерированных библиотек..." -ForegroundColor Yellow
$calculatorDirs = Get-ChildItem libraries -Name -ErrorAction SilentlyContinue | Where-Object { $_ -like "calculator*" }
$calculatorCount = $calculatorDirs.Count

if ($calculatorCount -gt 0) {
    Write-Host "✅ Найдено $calculatorCount библиотек калькуляторов" -ForegroundColor Green
} else {
    Write-Host "⚠️  Библиотеки калькуляторов не найдены. Генерируем..." -ForegroundColor Yellow
    
    try {
        Write-Host "📦 Генерация библиотек..." -ForegroundColor Yellow
        python scripts/generate_libraries.py
        
        $calculatorDirs = Get-ChildItem libraries -Name -ErrorAction SilentlyContinue | Where-Object { $_ -like "calculator*" }
        $calculatorCount = $calculatorDirs.Count
        
        if ($calculatorCount -gt 0) {
            Write-Host "✅ Сгенерировано $calculatorCount библиотек калькуляторов" -ForegroundColor Green
        } else {
            Write-Host "❌ Ошибка генерации библиотек" -ForegroundColor Red
            exit 1
        }
    } catch {
        Write-Host "❌ Ошибка генерации библиотек: $($_.Exception.Message)" -ForegroundColor Red
        exit 1
    }
}

# Проверяем Bazel конфигурацию
Write-Host "🔍 Проверка конфигурации Bazel..." -ForegroundColor Yellow
try {
    $bazelInfo = bazel info 2>&1
    if ($LASTEXITCODE -eq 0) {
        Write-Host "✅ Конфигурация Bazel корректна" -ForegroundColor Green
    } else {
        throw "Ошибка конфигурации Bazel"
    }
} catch {
    Write-Host "❌ Ошибка конфигурации Bazel: $($_.Exception.Message)" -ForegroundColor Red
    exit 1
}

# Тестовая сборка
Write-Host "🔍 Тестовая сборка..." -ForegroundColor Yellow
try {
    Write-Host "📦 Сборка основной библиотеки..." -ForegroundColor Yellow
    bazel build //:parallel_build_core --jobs=4
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "✅ Тестовая сборка успешна" -ForegroundColor Green
    } else {
        throw "Ошибка тестовой сборки"
    }
} catch {
    Write-Host "❌ Ошибка тестовой сборки: $($_.Exception.Message)" -ForegroundColor Red
    Write-Host "💡 Проверьте конфигурацию Bazel и зависимости" -ForegroundColor Yellow
    exit 1
}

# Запуск демонстрации
if (-not $DemoOnly) {
    Write-Host "🎯 Запуск демонстрации параллельной сборки..." -ForegroundColor Cyan
    Write-Host "=" * 60 -ForegroundColor Cyan
    
    try {
        python scripts/demo_parallel_build.py
    } catch {
        Write-Host "❌ Ошибка запуска демонстрации: $($_.Exception.Message)" -ForegroundColor Red
        Write-Host "💡 Запустите вручную: python scripts/demo_parallel_build.py" -ForegroundColor Yellow
    }
}

# Финальная информация
Write-Host "🎉 ПРОЕКТ ГОТОВ К ИСПОЛЬЗОВАНИЮ!" -ForegroundColor Green
Write-Host "=" * 60 -ForegroundColor Cyan

Write-Host "📊 Статистика проекта:" -ForegroundColor White
Write-Host "   Библиотеки калькуляторов: $calculatorCount" -ForegroundColor White
Write-Host "   Bazel версия: $bazelVersion" -ForegroundColor White
Write-Host "   Python версия: $pythonVersion" -ForegroundColor White

Write-Host "💡 Основные команды:" -ForegroundColor Cyan
Write-Host "   bazel build //libraries:calculator_libs --jobs=16" -ForegroundColor White
Write-Host "   bazel build //:parallel_build_demo" -ForegroundColor White
Write-Host "   bazel test //tests:build_performance_test" -ForegroundColor White
Write-Host "   bazel run //benchmarks:build_benchmark" -ForegroundColor White

Write-Host "🚀 Демонстрация:" -ForegroundColor Cyan
Write-Host "   python scripts/demo_parallel_build.py" -ForegroundColor White

Write-Host "📚 Документация:" -ForegroundColor Cyan
Write-Host "   README.md - Основная документация" -ForegroundColor White
Write-Host "   README-BAZEL.md - Документация по Bazel" -ForegroundColor White
Write-Host "   README-INFRASTRUCTURE.md - Документация по инфраструктуре" -ForegroundColor White

Write-Host "🎯 Проект готов демонстрировать массово-параллельную сборку!" -ForegroundColor Green
Write-Host "Используйте Bazel для максимальной производительности!" -ForegroundColor Yellow
