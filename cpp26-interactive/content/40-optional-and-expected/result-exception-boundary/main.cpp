#include <expected>
#include <iostream>
#include <stdexcept>

enum class ConfigError {
    missing
};

class ConfigException : public std::runtime_error {
  public:
    ConfigException() : std::runtime_error("config missing") {
    }
};

struct Cleanup {
    ~Cleanup() {
        std::cout << "cleanup\n";
    }
};

std::expected<int, ConfigError> load_config(bool available) {
    if (!available) {
        return std::unexpected(ConfigError::missing);
    }
    return 7;
}

int require_config(bool available) {
    Cleanup cleanup;
    auto result = load_config(available);
    if (!result) {
        // 应用边界无法继续时，把已知领域错误转成对应异常。
        throw ConfigException{};
    }
    return *result;
}

int main() {
    auto direct = load_config(false);
    std::cout << "direct error " << std::boolalpha
              << (!direct && direct.error() == ConfigError::missing) << '\n';
    try {
        std::cout << require_config(false) << '\n';
    } catch (const ConfigException &error) {
        std::cout << error.what() << '\n';
    }
}
