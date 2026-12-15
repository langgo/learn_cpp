/*
文件：examples/04_error_handling/04_02_range_exceptions_and_stack_unwinding.cpp
示例：下标异常传播与局部对象的栈展开
作用：访问三项 Samples 的下标 3，让异常经过 compute 和 forward 到达 main，并观察两个局部对象的析构顺序。
知识点：
  - 先查下标再访问数组，越界时抛出异常，不修改任何元素。
  - 异常会跳过后续语句，继续寻找调用者中能处理它的 catch。
  - 离开每层调用时，已经创建的局部对象会析构，这个过程称为栈展开。
背景与标准：
  对应《A Tour of C++》第三版 §4.2；书内第 44 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Samples {
public:
    explicit Samples(std::vector<double> values) : values_{std::move(values)} {}

    // 返回原元素的引用，Samples 销毁后不能再用；越界时抛出异常，元素不变。
    double& operator[](int index) {
        if (index < 0 || static_cast<std::size_t>(index) >= values_.size()) {
            throw std::out_of_range{"Samples::operator[]"}; // 检测失败后不访问存储。
        }

        return values_[static_cast<std::size_t>(index)];
    }

private:
    std::vector<double> values_;
};

class ScopeNotice {
public:
    // 保存原名称的地址，不复制字符串；直到对象析构并输出名称时，字符串都必须还在。
    explicit ScopeNotice(const char* name) : name_{name} { std::cout << "enter " << name_ << '\n'; }

    // 作用域正常结束或因异常退出，都会在析构时输出离开通知。
    ~ScopeNotice() { std::cout << "leave " << name_ << '\n'; }

    ScopeNotice(const ScopeNotice&) = delete;
    ScopeNotice& operator=(const ScopeNotice&) = delete;

private:
    // 只保存名称的地址，不复制或释放原字符串。
    const char* name_;
};

// 尝试写入下标 3；不足四项时抛出异常，失败的下标访问不改变样本。
void compute(Samples& samples) {
    ScopeNotice scope{"compute"};
    samples[3] = 99;

    // 本例只有三项，下标检查抛出异常，因此不会到达这条输出。
    std::cout << "unreachable\n";
}

// 这个函数无法恢复错误，不写 catch，让调用者处理异常。
void forward(Samples& samples) {
    ScopeNotice scope{"forward"};

    // 异常离开调用时，先析构 compute 的局部对象，再析构这里的局部对象。
    compute(samples);
}

int main() {
    Samples samples{{4, 9, 16}};
    try { forward(samples); }
    catch (const std::out_of_range& error) {
        std::cout << "caught " << error.what() << '\n';
    }

    assert(samples[1] > 8.9 && samples[1] < 9.1);

    std::cout << "continued\n";
}
