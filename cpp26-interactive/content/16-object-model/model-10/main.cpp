#include <iostream>

struct Immovable {
    int value;
    explicit Immovable(int number) : value(number) {
    }
    Immovable(const Immovable &) = delete;
    Immovable(Immovable &&) = delete;
};
Immovable direct() {
    return Immovable{7};
}
struct Value {
    int value;
    explicit Value(int number) : value(number) {
    }
    Value(const Value &) = default;
    Value(Value &&other) noexcept : value(other.value) {
        // 实验宏只记录实际移动；是否关闭可选消除由编译选项决定。
#ifdef COURSE_TRACE_MOVES
        std::cout << "move " << value << "\n";
#endif
    }
};
Value named() {
    Value result{9};
    return result;
}

int main() {
    // 同类型 prvalue 的直接构造不要求可用的复制或移动。
    Immovable first = direct();
    Value second = named();
    std::cout << first.value << " " << second.value << "\n";
}
