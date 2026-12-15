#include <exception>
#include <iostream>
#include <stdexcept>

enum class Check {
    pass,
    reject,
    io_error
};

class Undo {
  public:
    Undo(int &units, bool exception_only)
        : units_(units), old_(units), entering_(std::uncaught_exceptions()),
          exception_only_(exception_only) {
    }
    Undo(const Undo &) = delete;
    ~Undo() noexcept {
        // 未提交时默认回滚。对照模式只在异常计数增加时回滚。
        if (!committed_ &&
            (!exception_only_ || std::uncaught_exceptions() > entering_)) {
            units_ = old_;
        }
    }
    void commit() noexcept {
        committed_ = true;
    }

  private:
    int &units_;
    int old_;
    int entering_;
    bool exception_only_;
    bool committed_ = false;
};

bool save(int &units, Check check, bool exception_only) {
    Undo guard(units, exception_only);
    units = 20;
    if (check == Check::io_error) {
        throw std::runtime_error("validator");
    }
    if (check == Check::reject) {
        return false;
    }
    guard.commit();
    return true;
}

int try_save(Check check, bool exception_only) {
    int units = 10;
    try {
        save(units, check, exception_only);
    } catch (const std::runtime_error &) {
    }
    return units;
}

int main() {
    bool exception_only = false;
    std::cout << try_save(Check::pass, exception_only) << ' '
              << try_save(Check::reject, exception_only) << ' '
              << try_save(Check::io_error, exception_only) << '\n';
}
