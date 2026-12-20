#include <iostream>
#include <sstream>

struct TrackingBuffer : std::stringbuf {
    int sync_count{};
    // 记录流提出的同步请求，不声称数据已持久保存到外部设备。
    int sync() override {
        ++sync_count;
        return std::stringbuf::sync();
    }
};

int main() {
    TrackingBuffer buffer;
    std::ostream output{&buffer};
    output << "first\n";
    std::cout << "newline sync=" << buffer.sync_count << "\n";
    output << "second" << std::endl;
    std::cout << "endl sync=" << buffer.sync_count << "\n";
    output << "third" << std::flush;
    std::cout << "flush sync=" << buffer.sync_count << "\n";
    // 字符结果单独显示，便于与同步次数对比。
    std::cout << buffer.str() << "\n";
}
