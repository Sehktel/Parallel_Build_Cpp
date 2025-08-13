# =============================================================================
# Модуль мониторинга для Terraform
# Развертывает Prometheus и Grafana в Kubernetes
# =============================================================================

variable "namespace" {
  description = "Namespace для развертывания мониторинга"
  type        = string
}

variable "project_name" {
  description = "Название проекта"
  type        = string
}

variable "prometheus_config" {
  description = "Конфигурация Prometheus"
  type = object({
    retention_days = number
    storage_size   = string
    replicas       = number
  })
  default = {
    retention_days = 15
    storage_size   = "10Gi"
    replicas       = 1
  }
}

variable "grafana_config" {
  description = "Конфигурация Grafana"
  type = object({
    admin_password = string
    replicas       = number
    storage_size   = string
  })
  default = {
    admin_password = "admin123"
    replicas       = 1
    storage_size   = "5Gi"
  }
}

# PersistentVolumeClaim для Prometheus
resource "kubernetes_persistent_volume_claim" "prometheus_data" {
  metadata {
    name      = "prometheus-data"
    namespace = var.namespace
  }
  
  spec {
    access_modes = ["ReadWriteOnce"]
    resources {
      requests = {
        storage = var.prometheus_config.storage_size
      }
    }
  }
}

# PersistentVolumeClaim для Grafana
resource "kubernetes_persistent_volume_claim" "grafana_data" {
  metadata {
    name      = "grafana-data"
    namespace = var.namespace
  }
  
  spec {
    access_modes = ["ReadWriteOnce"]
    resources {
      requests = {
        storage = var.grafana_config.storage_size
      }
    }
  }
}

# ConfigMap для Prometheus
resource "kubernetes_config_map" "prometheus_config" {
  metadata {
    name      = "prometheus-config"
    namespace = var.namespace
  }
  
  data = {
    "prometheus.yml" = yamlencode({
      global = {
        scrape_interval = "15s"
        evaluation_interval = "15s"
      }
      
      rule_files = [
        "/etc/prometheus/rules/*.yml"
      ]
      
      scrape_configs = [
        {
          job_name = "kubernetes-pods"
          kubernetes_sd_configs = [
            {
              role = "pod"
            }
          ]
          relabel_configs = [
            {
              source_labels = ["__meta_kubernetes_pod_annotation_prometheus_io_scrape"]
              action = "keep"
              regex = true
            }
            {
              source_labels = ["__meta_kubernetes_pod_annotation_prometheus_io_path"]
              action = "replace"
              target_label = "__metrics_path__"
              regex = "(.+)"
            }
            {
              source_labels = ["__address__", "__meta_kubernetes_pod_annotation_prometheus_io_port"]
              action = "replace"
              regex = "([^:]+)(?::\d+)?;(\d+)"
              replacement = "$$1:$$2"
              target_label = "__address__"
            }
            {
              action = "labelmap"
              regex = "__meta_kubernetes_pod_label_(.+)"
            }
            {
              source_labels = ["__meta_kubernetes_namespace"]
              action = "replace"
              target_label = "kubernetes_namespace"
            }
            {
              source_labels = ["__meta_kubernetes_pod_name"]
              action = "replace"
              target_label = "kubernetes_pod_name"
            }
          ]
        }
      ]
    })
  }
}

# Deployment для Prometheus
resource "kubernetes_deployment" "prometheus" {
  metadata {
    name      = "prometheus"
    namespace = var.namespace
    labels = {
      app = "prometheus"
    }
  }
  
  spec {
    replicas = var.prometheus_config.replicas
    
    selector {
      match_labels = {
        app = "prometheus"
      }
    }
    
    template {
      metadata {
        labels = {
          app = "prometheus"
        }
      }
      
      spec {
        container {
          name  = "prometheus"
          image = "prom/prometheus:v2.45.0"
          
          args = [
            "--config.file=/etc/prometheus/prometheus.yml",
            "--storage.tsdb.path=/prometheus",
            "--storage.tsdb.retention.time=${var.prometheus_config.retention_days}d",
            "--web.console.libraries=/etc/prometheus/console_libraries",
            "--web.console.templates=/etc/prometheus/consoles",
            "--web.enable-lifecycle"
          ]
          
          port {
            container_port = 9090
          }
          
          volume_mount {
            name       = "prometheus-config"
            mount_path = "/etc/prometheus"
          }
          
          volume_mount {
            name       = "prometheus-data"
            mount_path = "/prometheus"
          }
        }
        
        volume {
          name = "prometheus-config"
          config_map {
            name = kubernetes_config_map.prometheus_config.metadata[0].name
          }
        }
        
        volume {
          name = "prometheus-data"
          persistent_volume_claim {
            claim_name = kubernetes_persistent_volume_claim.prometheus_data.metadata[0].name
          }
        }
      }
    }
  }
}

# Service для Prometheus
resource "kubernetes_service" "prometheus" {
  metadata {
    name      = "prometheus"
    namespace = var.namespace
    labels = {
      app = "prometheus"
    }
  }
  
  spec {
    selector = {
      app = "prometheus"
    }
    
    port {
      port        = 9090
      target_port = 9090
    }
    
    type = "ClusterIP"
  }
}

# Deployment для Grafana
resource "kubernetes_deployment" "grafana" {
  metadata {
    name      = "grafana"
    namespace = var.namespace
    labels = {
      app = "grafana"
    }
  }
  
  spec {
    replicas = var.grafana_config.replicas
    
    selector {
      match_labels = {
        app = "grafana"
      }
    }
    
    template {
      metadata {
        labels = {
          app = "grafana"
        }
      }
      
      spec {
        container {
          name  = "grafana"
          image = "grafana/grafana:10.0.0"
          
          env {
            name  = "GF_SECURITY_ADMIN_PASSWORD"
            value = var.grafana_config.admin_password
          }
          
          env {
            name  = "GF_INSTALL_PLUGINS"
            value = "grafana-piechart-panel,grafana-worldmap-panel"
          }
          
          port {
            container_port = 3000
          }
          
          volume_mount {
            name       = "grafana-data"
            mount_path = "/var/lib/grafana"
          }
        }
        
        volume {
          name = "grafana-data"
          persistent_volume_claim {
            claim_name = kubernetes_persistent_volume_claim.grafana_data.metadata[0].name
          }
        }
      }
    }
  }
}

# Service для Grafana
resource "kubernetes_service" "grafana" {
  metadata {
    name      = "grafana"
    namespace = var.namespace
    labels = {
      app = "grafana"
    }
  }
  
  spec {
    selector = {
      app = "grafana"
    }
    
    port {
      port        = 3000
      target_port = 3000
    }
    
    type = "ClusterIP"
  }
}

# Ingress для внешнего доступа (опционально)
resource "kubernetes_ingress_v1" "monitoring" {
  count = 0 # Отключено по умолчанию
  
  metadata {
    name      = "monitoring-ingress"
    namespace = var.namespace
    annotations = {
      "kubernetes.io/ingress.class" = "nginx"
    }
  }
  
  spec {
    rule {
      host = "monitoring.local"
      http {
        path {
          path      = "/prometheus"
          path_type = "Prefix"
          backend {
            service {
              name = "prometheus"
              port {
                number = 9090
              }
            }
          }
        }
        
        path {
          path      = "/grafana"
          path_type = "Prefix"
          backend {
            service {
              name = "grafana"
              port {
                number = 3000
              }
            }
          }
        }
      }
    }
  }
}

# Выводы
output "prometheus_service_name" {
  value = kubernetes_service.prometheus.metadata[0].name
}

output "grafana_service_name" {
  value = kubernetes_service.grafana.metadata[0].name
}

output "prometheus_pvc_name" {
  value = kubernetes_persistent_volume_claim.prometheus_data.metadata[0].name
}

output "grafana_pvc_name" {
  value = kubernetes_persistent_volume_claim.grafana_data.metadata[0].name
}
