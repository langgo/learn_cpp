#include <iostream>

class Buffer;
void clear(Buffer *buffer);

class Buffer {
  public:
    ~Buffer() {
        std::cout << "clean\n";
    }
};

// 删除定义放在完整类型之后，析构信息在 delete 点可见。
void clear(Buffer *buffer) {
    delete buffer;
}

int main() {
    // 原例只运行完整类型的合法分配与清理路径。
    clear(new Buffer);
}
