#!/usr/bin/env python3
import os
import sys
from pathlib import Path

def generate_namespace(template_path: Path, output_dir: Path, namespace_number: int):
    """
    Генерирует манифест для одного namespace
    
    Args:
        template_path: Путь к шаблону
        output_dir: Директория для сохранения манифеста
        namespace_number: Номер namespace
    """
    # Читаем шаблон
    with open(template_path, 'r') as f:
        content = f.read()
    
    # Заменяем placeholders
    namespace_name = f"calculator-{namespace_number}"
    content = content.replace("NAMESPACE_NAME", namespace_name)
    content = content.replace("CALCULATOR_VERSION", str(namespace_number))
    
    # Сохраняем манифест
    output_path = output_dir / f"{namespace_name}.yaml"
    with open(output_path, 'w') as f:
        f.write(content)

def main():
    # Определяем пути
    script_dir = Path(__file__).parent
    root_dir = script_dir.parent
    template_path = root_dir / "templates" / "k8s" / "namespace.yaml"
    output_dir = root_dir / "k8s_manifests"

    # Проверяем существование шаблона
    if not template_path.exists():
        print(f"Ошибка: шаблон не найден в {template_path}")
        sys.exit(1)

    # Создаем директорию для манифестов если её нет
    output_dir.mkdir(exist_ok=True)

    # Генерируем манифесты
    NUM_NAMESPACES = 1000
    for i in range(1, NUM_NAMESPACES + 1):
        print(f"Генерация манифеста {i}/{NUM_NAMESPACES}...")
        generate_namespace(template_path, output_dir, i)

    print("Генерация завершена успешно!")

if __name__ == "__main__":
    main()