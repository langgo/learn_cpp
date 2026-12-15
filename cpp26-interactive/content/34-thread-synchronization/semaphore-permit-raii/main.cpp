#include <iostream>
#include <semaphore>
#include <stdexcept>

class Permit {
  public:
    explicit Permit(std::counting_semaphore<3> &permits) : permits_(permits) {
        permits_.acquire();
    }

    Permit(const Permit &) = delete;
    Permit &operator=(const Permit &) = delete;

    ~Permit() {
        // 正常退出和异常展开都归还这一份许可。
        permits_.release();
    }

  private:
    std::counting_semaphore<3> &permits_;
};

int main() {
    std::counting_semaphore<3> permits{3};
    const auto run_one = [&permits](bool fail) {
        Permit guard{permits};
        if (fail)
            throw std::runtime_error{"task failed"};
    };
    try {
        run_one(true);
    } catch (const std::runtime_error &) {
        std::cout << "caught\n";
    }
    Permit first{permits};
    Permit second{permits};
    Permit third{permits};
    std::cout << "three permits acquired\n";
}
