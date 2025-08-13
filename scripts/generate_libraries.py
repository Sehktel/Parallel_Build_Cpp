#!/usr/bin/env python3
import os
import shutil
import sys
from pathlib import Path

def generate_library(template_path: Path, target_path: Path, lib_number: int):
    """
    Генерирует одну библиотеку из шаблона
    
    Args:
        template_path: Путь к шаблону
        target_path: Путь куда копировать библиотеку
        lib_number: Номер библиотеки (используется для модификации)
    """
    # Копируем шаблон
    if target_path.exists():
        shutil.rmtree(target_path)
    shutil.copytree(template_path, target_path)

    # Модифицируем CMakeLists.txt
    cmake_path = target_path / "CMakeLists.txt"
    with open(cmake_path, 'r') as f:
        content = f.read()
    
    content = content.replace("LIBRARY_NAME", f"calculator_{lib_number}")
    
    with open(cmake_path, 'w') as f:
        f.write(content)

    # Модифицируем calculator.cpp
    cpp_path = target_path / "src" / "calculator.cpp"
    with open(cpp_path, 'r') as f:
        content = f.read()
    
    content = content.replace("value + 1", f"value + {lib_number}")
    
    with open(cpp_path, 'w') as f:
        f.write(content)

def generate_root_cmake(libraries_path: Path, num_libraries: int):
    """
    Генерирует корневой CMakeLists.txt для библиотек
    """
    content = "# Автоматически сгенерированный файл\n\n"
    
    for i in range(1, num_libraries + 1):
        content += f"add_subdirectory(calculator_{i})\n"
    
    with open(libraries_path / "CMakeLists.txt", 'w') as f:
        f.write(content)

def main():
    # Определяем пути
    script_dir = Path(__file__).parent
    root_dir = script_dir.parent
    template_path = root_dir / "templates" / "library_template"
    libraries_path = root_dir / "libraries"

    # Проверяем существование шаблона
    if not template_path.exists():
        print(f"Ошибка: шаблон не найден в {template_path}")
        sys.exit(1)

    # Создаем директорию для библиотек если её нет
    libraries_path.mkdir(exist_ok=True)

    # Генерируем библиотеки
    NUM_LIBRARIES = 1000
    for i in range(1, NUM_LIBRARIES + 1):
        print(f"Генерация библиотеки {i}/{NUM_LIBRARIES}...")
        target_path = libraries_path / f"calculator_{i}"
        generate_library(template_path, target_path, i)

    # Генерируем корневой CMakeLists.txt
    generate_root_cmake(libraries_path, NUM_LIBRARIES)
    print("Генерация завершена успешно!")

if __name__ == "__main__":
    main()
