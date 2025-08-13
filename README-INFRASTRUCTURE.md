# 🏗️ Инфраструктура Parallel Build C++

Этот документ описывает инфраструктуру для проекта Parallel Build C++, включая Terraform, Helm, Prometheus и Grafana.

## 📋 Содержание

- [Terraform](#terraform)
- [Helm](#helm)
- [Prometheus](#prometheus)
- [Grafana](#grafana)
- [Быстрый старт](#быстрый-старт)
- [Мониторинг](#мониторинг)

## 🚀 Terraform

### Описание
Terraform используется для управления инфраструктурой как код (IaC). Автоматизирует развертывание:
- Namespace'ов Kubernetes
- Prometheus и Grafana
- Helm чартов приложений

### Структура
```
terraform/
├── main.tf                 # Основная конфигурация
├── variables.tf            # Переменные (если нужны)
├── outputs.tf              # Выводы
└── modules/
    └── monitoring/         # Модуль мониторинга
        └── main.tf
```

### Команды
```bash
# Инициализация
cd terraform
terraform init

# Планирование
terraform plan

# Применение
terraform apply

# Уничтожение
terraform destroy
```

## 🚢 Helm

### Описание
Helm чарт для развертывания приложения калькулятора в Kubernetes с поддержкой мониторинга.

### Структура
```
helm-charts/calculator-app/
├── Chart.yaml              # Метаданные чарта
├── values.yaml             # Значения по умолчанию
└── templates/              # Шаблоны Kubernetes
    ├── deployment.yaml     # Deployment
    ├── service.yaml        # Service
    ├── servicemonitor.yaml # ServiceMonitor для Prometheus
    └── _helpers.tpl        # Вспомогательные функции
```

### Команды
```bash
# Установка чарта
helm install calculator-app ./helm-charts/calculator-app

# Обновление
helm upgrade calculator-app ./helm-charts/calculator-app

# Удаление
helm uninstall calculator-app

# Проверка статуса
helm status calculator-app
```

## 📊 Prometheus

### Описание
Prometheus собирает метрики с приложения и инфраструктуры Kubernetes.

### Конфигурация
- **Файл**: `monitoring/prometheus/prometheus.yml`
- **Правила алертов**: `monitoring/prometheus/rules/alerts.yml`
- **Порт**: 9090

### Основные метрики
- Запросы в секунду
- Время ответа
- Частота ошибок
- Использование ресурсов

### Алерты
- Высокое использование CPU/Memory
- Высокая частота ошибок
- Медленный ответ
- Недоступность подов

## 📈 Grafana

### Описание
Grafana предоставляет визуализацию метрик и дашборды для мониторинга.

### Конфигурация
- **Порт**: 3000
- **Логин**: admin
- **Пароль**: admin123 (изменяется в Terraform)

### Дашборды
- **Calculator App**: Мониторинг приложения
- **Kubernetes**: Состояние кластера
- **Prometheus**: Состояние самого Prometheus

## 🚀 Быстрый старт

### Предварительные требования
1. Kubernetes кластер (локальный или удаленный)
2. kubectl настроен
3. Terraform установлен
4. Helm установлен

### Пошаговое развертывание

#### 1. Клонирование репозитория
```bash
git clone <your-repo>
cd parallel-build-cpp
```

#### 2. Развертывание инфраструктуры
```bash
cd terraform
terraform init
terraform plan
terraform apply
```

#### 3. Проверка развертывания
```bash
kubectl get pods -n monitoring
kubectl get pods -n calculator-app
```

#### 4. Доступ к сервисам
```bash
# Prometheus
kubectl port-forward -n monitoring svc/prometheus 9090:9090

# Grafana
kubectl port-forward -n monitoring svc/grafana 3000:3000
```

#### 5. Установка приложения
```bash
helm install calculator-app ./helm-charts/calculator-app
```

## 📊 Мониторинг

### Метрики приложения
Приложение должно экспортировать следующие метрики:

```cpp
// Пример метрик для C++ приложения
#include <prometheus/counter.h>
#include <prometheus/histogram.h>

// Счетчик запросов
prometheus::Counter& requests_total = prometheus::BuildCounter()
    .Name("calculator_requests_total")
    .Help("Total number of requests")
    .Register(registry);

// Гистограмма времени ответа
prometheus::Histogram& response_time = prometheus::BuildHistogram()
    .Name("calculator_response_time_seconds")
    .Help("Response time in seconds")
    .Register(registry);

// Счетчик ошибок
prometheus::Counter& errors_total = prometheus::BuildCounter()
    .Name("calculator_errors_total")
    .Help("Total number of errors")
    .Register(registry);
```

### Endpoint метрик
- **Путь**: `/metrics`
- **Порт**: 8080
- **Формат**: Prometheus text format

### Аннотации для Kubernetes
```yaml
metadata:
  annotations:
    prometheus.io/scrape: "true"
    prometheus.io/port: "8080"
    prometheus.io/path: "/metrics"
```

## 🔧 Настройка

### Переменные Terraform
Основные настройки в `terraform/main.tf`:
- Количество реплик
- Размер хранилища
- Пароли (в продакшене использовать секреты)

### Значения Helm
Настройки в `helm-charts/calculator-app/values.yaml`:
- Ресурсы (CPU/Memory)
- Количество реплик
- Настройки мониторинга

### Конфигурация Prometheus
- Интервалы сбора метрик
- Правила алертов
- Конфигурация scraping

## 🚨 Алертинг

### Настройка алертов
1. Алерты определены в `monitoring/prometheus/rules/alerts.yml`
2. Настройте AlertManager для отправки уведомлений
3. Интеграция с Slack/Email/Telegram

### Основные алерты
- **Critical**: Недоступность сервисов, высокая частота ошибок
- **Warning**: Высокое использование ресурсов, медленный ответ

## 📚 Дополнительные ресурсы

- [Terraform Documentation](https://www.terraform.io/docs)
- [Helm Documentation](https://helm.sh/docs)
- [Prometheus Documentation](https://prometheus.io/docs)
- [Grafana Documentation](https://grafana.com/docs)

## 🤝 Поддержка

При возникновении проблем:
1. Проверьте логи: `kubectl logs -n <namespace> <pod-name>`
2. Проверьте статус: `kubectl get all -n <namespace>`
3. Проверьте события: `kubectl get events -n <namespace>`
4. Создайте issue в репозитории

## 🔒 Безопасность

### Рекомендации для продакшена
1. Используйте секреты для паролей
2. Настройте RBAC
3. Включите TLS для всех сервисов
4. Ограничьте доступ к API
5. Регулярно обновляйте образы
