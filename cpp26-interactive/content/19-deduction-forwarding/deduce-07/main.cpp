#include <iostream>
#include <utility>
#include <type_traits>

struct Record {
    int value;
    explicit Record(int number) : value(number) {
    }
    Record(const Record &other) : value(other.value) {
        std::cout << "copy\n";
    }
    Record(Record &&other) noexcept : value(other.value) {
        other.value = 0;
        std::cout << "move\n";
    }
};

int main() {
    Record source{7};
    const Record frozen{9};
    // move 保留 const，不能匹配需要可修改源对象的 Record&&。
    Record moved{std::move(source)};
    Record copied{std::move(frozen)};
    static_assert(std::is_same<decltype(std::move(frozen)), const Record &&>::value,
                  "move preserves const");
    std::cout << source.value << " " << moved.value << " " << frozen.value << " "
              << copied.value << "\n";
}
