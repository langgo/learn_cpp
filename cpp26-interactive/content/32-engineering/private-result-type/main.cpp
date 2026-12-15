#include <iostream>

class Store {
    struct Ticket {
        int code;
    };

  public:
    static Ticket issue();
};

Store::Ticket Store::issue() {
    return {7};
}

int main() {
    // 客户端可以推导返回类型，也可以读取返回对象的公开成员。
    auto ticket = Store::issue();
    std::cout << ticket.code << '\n';
}
