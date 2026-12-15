#include <iostream>

template <class... Operators> class RecoveryLog {
    // 把友元声明展开到每个指定类型。
    friend Operators...;
    int retries_ = 3;
};

struct Restore {
    template <class Log> static void run(Log &log) {
        log.retries_ = 8;
    }
};

struct Check {
    template <class Log> static int read(const Log &log) {
        return log.retries_;
    }
};

int main() {
    RecoveryLog<Restore, Check> log;
    Restore::run(log);
    std::cout << Check::read(log) << '\n';
}
