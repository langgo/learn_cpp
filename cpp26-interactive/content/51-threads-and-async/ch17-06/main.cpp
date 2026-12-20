#include <iostream>
#include <thread>
#include <stop_token>

int main() {
    std::stop_source source;
    auto token = source.get_token();
    std::cout << std::boolalpha << token.stop_requested() << "\n";
    // 先记录停止请求，再启动任务，因此观察结果不依赖调度。
    source.request_stop();
    // 捕获的令牌观察这份外部停止状态，由任务自己决定处理方式。
    std::jthread worker([token] {
        if (token.stop_requested()) {
            std::cout << "stop observed\n";
            return;
        }
        std::cout << "continue work\n";
    });
}
