#include <future>
#include <iostream>
#include <sstream>
#include <string>
#include <syncstream>
#include <thread>

int main() {
#if __cpp_lib_syncbuf >= 201803L
    std::ostringstream output;
    std::promise<void> written_a, written_b, release;
    auto a_ready = written_a.get_future();
    auto b_ready = written_b.get_future();
    const auto allow_emit = release.get_future().share();

    auto write = [&](int value, std::promise<void> &written) {
        std::osyncstream line(output);
        // 默认 flush 只登记刷新请求。
        line << "rev=" << value << '\n' << std::flush;
        written.set_value();
        allow_emit.wait();
        line.emit();
    };

    std::jthread a([&] {
        write(2, written_a);
    });
    std::jthread b([&] {
        write(5, written_b);
    });
    a_ready.wait();
    b_ready.wait();
    std::cout << std::boolalpha << output.str().empty() << '\n';
    release.set_value();
    a.join();
    b.join();
    const std::string text = output.str();
    // 两次发布可换序，只核对完整记录。
    const bool complete = text == "rev=2\nrev=5\n" || text == "rev=5\nrev=2\n";
    std::cout << complete << '\n';
#else
    // 报告当前标准库没有同步流接口。
    std::cout << "syncstream unavailable: standard branch not executed\n";
#endif
}
