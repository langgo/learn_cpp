#include <iostream>

struct Status {
    unsigned channel : 3;
    unsigned ready : 1;
};

int main() {
    Status state{2, 1};
    auto &[channel, ready] = state;
    // const 引用读取原位域的值并保存转换产生的临时对象。
    const unsigned &cached = channel;
    channel = 5;
    std::cout << state.channel << ' ' << cached << ' ' << ready << '\n';
}
