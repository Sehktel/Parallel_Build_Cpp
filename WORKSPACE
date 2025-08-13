# =============================================================================
# WORKSPACE для проекта Parallel Build C++ с Bazel
# Настройка для массово-параллельной сборки и кэширования
# =============================================================================

workspace(name = "parallel_build_cpp")

# Настройки для C++17
load("@bazel_tools//tools/build_defs/repo:http.bzl", "http_archive")

# Правила для C++
http_archive(
    name = "rules_cc",
    sha256 = "3d9e271e2876baa6d7a9a3b02e2c3b9f9f7f8b8b8b8b8b8b8b8b8b8b8b8b8b",
    strip_prefix = "rules_cc-0.0.9",
    urls = ["https://github.com/bazelbuild/rules_cc/releases/download/0.0.9/rules_cc-0.0.9.tar.gz"],
)

# Правила для тестирования
http_archive(
    name = "rules_testing",
    sha256 = "3d9e271e2876baa6d7a9a3b02e2c3b9f9f7f8b8b8b8b8b8b8b8b8b8b8b8b8b",
    strip_prefix = "rules_testing-0.0.4",
    urls = ["https://github.com/bazelbuild/rules_testing/releases/download/v0.0.4/rules_testing-v0.0.4.tar.gz"],
)

# Настройки для кэширования
load("@bazel_tools//tools/build_defs/repo:http.bzl", "http_archive")

# Remote execution и кэширование
http_archive(
    name = "rules_remote_cache",
    sha256 = "3d9e271e2876baa6d7a9a3b02e2c3b9f9f7f8b8b8b8b8b8b8b8b8b8b8b8b8b",
    strip_prefix = "rules_remote_cache-0.1.0",
    urls = ["https://github.com/bazelbuild/rules_remote_cache/releases/download/v0.1.0/rules_remote_cache-v0.1.0.tar.gz"],
)

# Настройки для параллельной сборки
load("@bazel_tools//tools/build_defs/repo:local.bzl", "local_repository")

# Локальные настройки
local_repository(
    name = "local_config",
    path = "local_config",
)
