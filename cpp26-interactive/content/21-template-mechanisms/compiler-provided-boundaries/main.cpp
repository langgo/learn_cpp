#include <compare>
#include <concepts>
#include <functional>
#include <iostream>
#include <string>
#include <utility>

template <class T> struct Box {
    T value;
    explicit Box(T item) : value(item) {
    }
};

struct Counter {
    int value{3};
};

struct Plain {
    int value;
};

struct Compared {
    int value;
    // 明确默认化 <=> 后，C++20 还会隐式声明匹配的默认 operator==。
    auto operator<=>(const Compared &) const = default;
};

template <class T>
concept EqualityComparableHere = requires(const T &left, const T &right) {
    { left == right } -> std::same_as<bool>;
};

template <class T>
concept HashableHere = requires(const T &value) { std::hash<T>{}(value); };

template <class T>
concept ToStringHere = requires(const T &value) { std::to_string(value); };

int main() {
    auto add_two = [offset = 2](int value) {
        return value + offset;
    };
    Box box{7};
    Counter counter;
    std::cout << "language: " << add_two(3) << ' ' << box.value << ' ' << counter.value
              << '\n';

    Compared first{7};
    Compared second{7};
    std::cout << std::boolalpha << "comparison: " << (first == second) << '\n';
    std::cout << "plain extras: " << EqualityComparableHere<Plain> << ' '
              << HashableHere<Plain> << ' ' << ToStringHere<Plain> << '\n';

    Plain left{1};
    Plain right{2};
    std::swap(left, right);
    Plain *allocated = new Plain{7};
    std::cout << "library/runtime: " << left.value << ' ' << right.value << ' '
              << allocated->value << '\n';
    delete allocated;
}
