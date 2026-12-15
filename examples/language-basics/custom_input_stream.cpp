// 教学补充：自定义 operator>>、链式读取与流的条件判断。
// 最低标准：C++17（整数 from_chars）；默认按 C++23 验证。

#include <cassert>
#include <charconv>
#include <cctype>
#include <cstddef>
#include <iostream>
#include <string>
#include <system_error>
#include <utility>

class SimpleInputStream {
public:
    explicit SimpleInputStream(std::string text)
        : text_{std::move(text)}
    {
    }

    SimpleInputStream& operator>>(std::string& value)
    {
        if (failed_) {
            return *this;
        }

        while (position_ < text_.size() && is_space(text_[position_])) {
            ++position_;
        }
        if (position_ == text_.size()) {
            failed_ = true;
            return *this;
        }

        const std::size_t begin{position_};
        while (position_ < text_.size() && !is_space(text_[position_])) {
            ++position_;
        }
        value = text_.substr(begin, position_ - begin);
        return *this;
    }

    SimpleInputStream& operator>>(int& value)
    {
        std::string word;
        if (!(*this >> word)) {
            return *this;
        }

        int parsed{0};
        const char* end{word.data() + word.size()};
        const auto result{std::from_chars(word.data(), end, parsed)};
        // 要求整个词是可表示的十进制整数；失败时保留调用方原值。
        if (result.ec != std::errc{} || result.ptr != end) {
            failed_ = true;
            return *this;
        }
        value = parsed;
        return *this;
    }

    explicit operator bool() const noexcept
    {
        return !failed_;
    }

    bool fail() const noexcept
    {
        return failed_;
    }

private:
    static bool is_space(char value)
    {
        // cctype 接口要求 EOF 或可由 unsigned char 表示的值。
        return std::isspace(static_cast<unsigned char>(value)) != 0;
    }

    std::string text_;
    std::size_t position_{0};
    bool failed_{false};
};

int main()
{
    SimpleInputStream input{"up right stop"};
    std::string action;
    int count{0};
    while (input >> action) {
        ++count;
        std::cout << "action = " << action << '\n';
    }
    assert(count == 3 && input.fail());
    std::cout << std::boolalpha << "after loop: failed = " << input.fail() << '\n';

    SimpleInputStream command{"move 3 4"};
    int x{0};
    int y{0};
    SimpleInputStream& returned = command >> action >> x >> y;
    assert(&returned == &command && command && action == "move" && x == 3 && y == 4);
    std::cout << "command = " << action << ", x = " << x << ", y = " << y << '\n';

    SimpleInputStream invalid{"oops 9"};
    int value{42};
    invalid >> value;
    assert(invalid.fail() && value == 42);
    invalid >> value;
    assert(invalid.fail() && value == 42);
    std::cout << "invalid input: failed = " << invalid.fail() << ", value = " << value << '\n';
}
