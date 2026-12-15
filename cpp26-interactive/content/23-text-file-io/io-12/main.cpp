#include <iostream>
#include <string>
#include <limits>
#include <charconv>
#include <string_view>
#include <system_error>

int main() {
    // 从本实现的 int 最大值构造必定越界的十进制文本。
    std::string too_large = std::to_string(std::numeric_limits<int>::max()) + "0";
    std::string_view samples[]{"42", "42x", too_large, " 42"};
    for (std::string_view text : samples) {
        int saved{7};
        int candidate{saved};
        auto [ptr, error] =
            std::from_chars(text.data(), text.data() + text.size(), candidate);
        if (error == std::errc::result_out_of_range) {
            std::cout << "range " << candidate << "\n"; // 超范围时原值不改变。
        } else if (error == std::errc::invalid_argument) {
            std::cout << "invalid " << candidate << "\n";
        } else if (error == std::errc{} && ptr == text.data() + text.size()) {
            saved = candidate;
            std::cout << "complete " << saved << "\n";
        } else {
            std::cout << "trailing candidate=" << candidate << " saved=" << saved
                      << "\n";
        }
    }
}
