# =============================================================================
# Скрипт установки Bazel для Windows
# =============================================================================

param(
    [switch]$Force,
    [string]$Version = "latest"
)

Write-Host "🚀 Установка Bazel для Windows..." -ForegroundColor Green

# Проверяем, установлен ли уже Bazel
try {
    $bazelVersion = bazel --version 2>$null
    if ($bazelVersion -and -not $Force) {
        Write-Host "✅ Bazel уже установлен: $bazelVersion" -ForegroundColor Green
        Write-Host "Используйте -Force для переустановки" -ForegroundColor Yellow
        exit 0
    }
} catch {
    Write-Host "ℹ️  Bazel не найден, продолжаем установку..." -ForegroundColor Yellow
}

# Проверяем наличие Chocolatey
try {
    $chocoVersion = choco --version 2>$null
    Write-Host "✅ Chocolatey найден: $chocoVersion" -ForegroundColor Green
} catch {
    Write-Host "❌ Chocolatey не найден. Устанавливаем..." -ForegroundColor Red
    
    # Устанавливаем Chocolatey
    Write-Host "📦 Установка Chocolatey..." -ForegroundColor Yellow
    Set-ExecutionPolicy Bypass -Scope Process -Force
    [System.Net.ServicePointManager]::SecurityProtocol = [System.Net.ServicePointManager]::SecurityProtocol -bor 3072
    iex ((New-Object System.Net.WebClient).DownloadString('https://community.chocolatey.org/install.ps1'))
    
    # Обновляем PATH
    $env:Path = [System.Environment]::GetEnvironmentVariable("Path","Machine") + ";" + [System.Environment]::GetEnvironmentVariable("Path","User")
}

# Устанавливаем Bazel
Write-Host "📦 Установка Bazel через Chocolatey..." -ForegroundColor Yellow
try {
    choco install bazel -y
    if ($LASTEXITCODE -eq 0) {
        Write-Host "✅ Bazel успешно установлен!" -ForegroundColor Green
    } else {
        throw "Ошибка установки через Chocolatey"
    }
} catch {
    Write-Host "❌ Ошибка установки через Chocolatey: $($_.Exception.Message)" -ForegroundColor Red
    Write-Host "🔄 Попытка ручной установки..." -ForegroundColor Yellow
    
    # Ручная установка
    $bazelUrl = "https://github.com/bazelbuild/bazel/releases/latest/download/bazel-5.3.0-windows-x86_64.exe"
    $bazelPath = "$env:USERPROFILE\bazel.exe"
    
    Write-Host "📥 Скачивание Bazel..." -ForegroundColor Yellow
    Invoke-WebRequest -Uri $bazelUrl -OutFile $bazelPath
    
    # Перемещаем в PATH
    $targetPath = "$env:USERPROFILE\AppData\Local\Microsoft\WinGet\Packages"
    if (-not (Test-Path $targetPath)) {
        New-Item -ItemType Directory -Path $targetPath -Force
    }
    
    Move-Item $bazelPath "$targetPath\bazel.exe" -Force
    
    # Добавляем в PATH
    $userPath = [Environment]::GetEnvironmentVariable("Path", "User")
    if ($userPath -notlike "*$targetPath*") {
        [Environment]::SetEnvironmentVariable("Path", "$userPath;$targetPath", "User")
        $env:Path = "$env:Path;$targetPath"
    }
}

# Проверяем установку
Write-Host "🔍 Проверка установки..." -ForegroundColor Yellow
try {
    $bazelVersion = bazel --version
    Write-Host "✅ Bazel успешно установлен: $bazelVersion" -ForegroundColor Green
    
    # Показываем информацию о системе
    Write-Host "📊 Информация о системе:" -ForegroundColor Cyan
    bazel info
    
} catch {
    Write-Host "❌ Ошибка проверки установки: $($_.Exception.Message)" -ForegroundColor Red
    Write-Host "💡 Попробуйте перезапустить PowerShell или перезагрузить компьютер" -ForegroundColor Yellow
    exit 1
}

# Создаем базовую конфигурацию Bazel
Write-Host "⚙️  Создание базовой конфигурации..." -ForegroundColor Yellow
$bazelrcPath = ".bazelrc.local"
if (-not (Test-Path $bazelrcPath)) {
    @"
# Локальные настройки Bazel для Windows
build --enable_platform_specific_config
build --cxxopt=/std:c++17
build --cxxopt=/O2
build --cxxopt=/W3

# Настройки для Windows
build:windows --cxxopt=/std:c++17
build:windows --cxxopt=/O2
build:windows --cxxopt=/W3

# Параллельная сборка
build --jobs=8
build --local_cpu_resources=8
build --local_ram_resources=4096
"@ | Out-File -FilePath $bazelrcPath -Encoding UTF8
    
    Write-Host "✅ Создан файл .bazelrc.local" -ForegroundColor Green
}

Write-Host "🎉 Установка Bazel завершена успешно!" -ForegroundColor Green
Write-Host "💡 Теперь вы можете использовать команды:" -ForegroundColor Cyan
Write-Host "   bazel build //..." -ForegroundColor White
Write-Host "   bazel test //..." -ForegroundColor White
Write-Host "   bazel run //:parallel_build_demo" -ForegroundColor White
