# =============================================================================
# Основной файл Terraform для проекта Parallel Build C++
# Развертывание инфраструктуры: K8s кластер, мониторинг, приложения
# =============================================================================

terraform {
  required_version = ">= 1.0"
  
  required_providers {
    kubernetes = {
      source  = "hashicorp/kubernetes"
      version = "~> 2.25"
    }
    helm = {
      source  = "hashicorp/helm"
      version = "~> 2.12"
    }
    kubectl = {
      source  = "gavinbunney/kubectl"
      version = "~> 1.14"
    }
  }
  
  # Рекомендуется использовать удаленный бэкенд для продакшена
  # backend "s3" {
  #   bucket = "parallel-build-terraform-state"
  #   key    = "prod/terraform.tfstate"
  #   region = "us-west-2"
  # }
}

# Провайдер Kubernetes (предполагается, что кластер уже существует)
provider "kubernetes" {
  config_path = "~/.kube/config"
}

provider "helm" {
  kubernetes {
    config_path = "~/.kube/config"
  }
}

provider "kubectl" {
  config_path = "~/.kube/config"
}

# Локальные переменные
locals {
  project_name = "parallel-build-cpp"
  environment  = "development"
  
  # Настройки мониторинга
  monitoring_namespace = "monitoring"
  app_namespace       = "calculator-app"
  
  # Настройки Prometheus
  prometheus_retention_days = 15
  prometheus_storage_size  = "10Gi"
  
  # Настройки Grafana
  grafana_admin_password = "admin123" # В продакшене использовать секреты!
}

# Создаем namespace для мониторинга
resource "kubernetes_namespace" "monitoring" {
  metadata {
    name = local.monitoring_namespace
    labels = {
      name = local.monitoring_namespace
      app  = "monitoring"
    }
  }
}

# Создаем namespace для приложения
resource "kubernetes_namespace" "calculator_app" {
  metadata {
    name = local.app_namespace
    labels = {
      name = local.app_namespace
      app  = "calculator-app"
    }
  }
}

# Модуль для развертывания Prometheus
module "prometheus" {
  source = "./modules/monitoring"
  
  namespace = kubernetes_namespace.monitoring.metadata[0].name
  project_name = local.project_name
  
  prometheus_config = {
    retention_days = local.prometheus_retention_days
    storage_size   = local.prometheus_storage_size
    replicas       = 1
  }
  
  depends_on = [kubernetes_namespace.monitoring]
}

# Модуль для развертывания Grafana
module "grafana" {
  source = "./modules/monitoring"
  
  namespace = kubernetes_namespace.monitoring.metadata[0].name
  project_name = local.project_name
  
  grafana_config = {
    admin_password = local.grafana_admin_password
    replicas       = 1
    storage_size   = "5Gi"
  }
  
  depends_on = [kubernetes_namespace.monitoring]
}

# Развертывание Helm чарта для приложения
resource "helm_release" "calculator_app" {
  name       = "calculator-app"
  namespace  = kubernetes_namespace.calculator_app.metadata[0].name
  chart      = "../helm-charts/calculator-app"
  
  # Значения для Helm чарта
  set {
    name  = "replicaCount"
    value = "3"
  }
  
  set {
    name  = "image.repository"
    value = "calculator-app"
  }
  
  set {
    name  = "image.tag"
    value = "latest"
  }
  
  set {
    name  = "service.type"
    value = "ClusterIP"
  }
  
  # Включаем ServiceMonitor для Prometheus
  set {
    name  = "monitoring.enabled"
    value = "true"
  }
  
  depends_on = [kubernetes_namespace.calculator_app]
}

# Вывод важной информации
output "monitoring_namespace" {
  value = kubernetes_namespace.monitoring.metadata[0].name
}

output "app_namespace" {
  value = kubernetes_namespace.calculator_app.metadata[0].name
}

output "prometheus_url" {
  value = "http://localhost:9090"
  description = "URL для доступа к Prometheus (через port-forward)"
}

output "grafana_url" {
  value = "http://localhost:3000"
  description = "URL для доступа к Grafana (через port-forward)"
}

output "grafana_admin_password" {
  value     = local.grafana_admin_password
  sensitive = true
  description = "Пароль администратора Grafana"
}
