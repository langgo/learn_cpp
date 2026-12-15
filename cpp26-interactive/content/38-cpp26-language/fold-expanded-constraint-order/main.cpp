#include <iostream>

template <class R>
concept Runnable = requires(R &row) { row.run(); };

template <class R>
concept SafeRun = Runnable<R> && requires(R &row) {
    { row.run() } noexcept;
};

template <class... R>
    requires(Runnable<R> && ...)
void batch(R &...rows) {
    std::cout << "checked\n";
    (rows.run(), ...);
}

template <class... R>
    requires(SafeRun<R> && ...)
void batch(R &...rows) noexcept {
    std::cout << "noexcept\n";
    (rows.run(), ...);
}

struct Fast {
    void run() noexcept {
    }
};
struct MayFail {
    void run() {
        throw 1;
    }
};

template <class... R> void inspect(R &...rows) {
    // 先确认工具链能为这组实参选出重载。
    if constexpr (requires { batch(rows...); }) {
        try {
            batch(rows...);
        } catch (int) {
            std::cout << "caught\n";
        }
    } else {
        std::cout << "ambiguous\n";
    }
}

int main() {
    Fast fast;
    inspect();
    inspect(fast);
    [[maybe_unused]] MayFail failing;
    inspect(failing);
}
