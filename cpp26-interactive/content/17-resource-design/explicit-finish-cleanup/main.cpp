#include <iostream>
#include <stdexcept>
#include <type_traits>

class Session {
    int &release_count_;

  public:
    explicit Session(int &count) : release_count_(count) {
        std::cout << "acquire\n";
    }
    Session(const Session &) = delete;
    Session &operator=(const Session &) = delete;

    void finish(bool fail) {
        if (fail) {
            throw std::runtime_error("finish failed");
        }
        std::cout << "finished\n";
    }
    ~Session() noexcept {
        // 模拟不会失败的句柄释放；这里只计数，不再次提交业务操作。
        ++release_count_;
    }
};

int main() {
    static_assert(std::is_nothrow_destructible<Session>::value,
                  "cleanup must not throw");
    int releases{0};
    try {
        Session session{releases};
        session.finish(true);
    } catch (const std::runtime_error &error) {
        std::cout << error.what() << '\n';
    }
    std::cout << "releases " << releases << '\n';
}
