#include <iostream>

struct Result {
    int value;
    bool ok;

    explicit operator bool() const {
        return ok;
    }
};

Result parse(int input) {
    return {input, input >= 0};
}

void report(int input) {
    // if 判断的是整个 Result，value 和 ok 则用来读取字段。
    if (auto [value, ok] = parse(input))
        std::cout << "accepted " << value << ' ' << ok << '\n';
    else
        std::cout << "rejected " << ok << '\n';
}

int main() {
    report(42);
    report(-1);
}
