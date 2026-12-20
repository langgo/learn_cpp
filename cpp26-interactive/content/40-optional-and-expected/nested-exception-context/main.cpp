#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

class ConfigReadError : public std::exception {
  public:
    const char *what() const noexcept override {
        return "load config failed";
    }
};

void load_config(const std::string &path) {
    try {
        if (path.empty())
            throw std::invalid_argument("empty path");
    } catch (const std::invalid_argument &) {
        // 附加读取配置的上下文，同时保留原异常。
        std::throw_with_nested(ConfigReadError{});
    }
}

void print_error(const std::exception &error) {
    std::cout << error.what() << '\n';
    try {
        std::rethrow_if_nested(error);
    } catch (const std::exception &cause) {
        print_error(cause);
    }
}

int main() {
    try {
        load_config("");
    } catch (const std::exception &error) {
        print_error(error);
    }
}
