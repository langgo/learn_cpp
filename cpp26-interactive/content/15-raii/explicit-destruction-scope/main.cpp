#include <iostream>

struct Session {
    ~Session() {
        std::cout << "close\n";
    }
};

int main() {
    {
        // 把需要先结束的对象放在内层块，离开块时自动析构。
        Session session;
    }
    // 执行后续语句时，内层对象已经完成清理。
    std::cout << "continue\n";
    return 0;
}
