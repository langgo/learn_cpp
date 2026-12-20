#include <iostream>

class Handle {
    int id_;

  public:
    explicit Handle(int id) : id_(id) {
    }
    explicit operator bool() const {
        return id_ != 0;
    }
};

int main() {
    Handle handle{7};
    if (handle)
        std::cout << "valid\n";
    // explicit bool 允许上下文判断，不允许普通复制初始化。
    bool ready = static_cast<bool>(handle);
    std::cout << std::boolalpha << ready << " " << !Handle{0} << "\n";
}
