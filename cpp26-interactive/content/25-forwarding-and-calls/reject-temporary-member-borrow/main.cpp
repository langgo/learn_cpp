#include <iostream>
#include <string>
#include <string_view>

struct Response {
    std::string body;

    std::string_view body_view() const & noexcept {
        return body;
    }

    // 右值所有者可能在当前语句结束时销毁。
    std::string_view body_view() const && = delete;
};

int main() {
    const Response response{"hello"};
    const auto view = response.body_view();
    std::cout << view << '\n';
}
