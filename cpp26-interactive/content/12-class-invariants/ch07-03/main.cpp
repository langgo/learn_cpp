#include <iostream>

class Counter {
    int count_;

  public:
    explicit Counter(int count) : count_(count) {
    }
    // 尾部只读限定约束当前对象访问，不是给返回整数加限定。
    int value() const {
        return count_;
    }
};

int main() {
    // 只读对象需要可接受只读访问的成员函数。
    const Counter counter{7};
    std::cout << counter.value() << "\n";
}
