// 对应《A Tour of C++》§2.1，原书第 15 页。
// 来源说明：补充示例：原书引言没有 Length/Unit 程序，构造约束是基于本章主题的补充。
// 教学重点：用类与枚举构建用户定义类型，让接口表达裸整数不能保证的含义。

#include <cassert>
#include <iostream>
#include <stdexcept>

// 类把底层整数与长度约束组合成用户类型，用户通过公开接口读取。
class Length {
public:
    // 成员初始化列表先设置 value_；explicit 防止把普通 int 隐式当作 Length。
    explicit Length(int value) : value_{value}
    {
        // 负值使构造抛出异常，对象不会构造完成，不能得到违反约束的 Length。
        if (value < 0) {
            throw std::invalid_argument{"negative length"};
        }
    }

    // const 成员函数可用于只读对象；按值返回 int，不暴露可写内部引用。
    int value() const
    {
        return value_;
    }

private:
    // 私有表示防止用户跳过构造检查；公开接口不提供修改长度的操作。
    int value_;
};

// 作用域枚举给单位命名，枚举项用 Unit:: 限定，也不能隐式混成整数。
enum class Unit { millimetre, centimetre };

int main()
{
    const Length length{12};
    const Unit unit{Unit::centimetre};
    // 检查类保存的值和枚举比较结果；两种用户定义类型分别表达长度与单位。
    assert(length.value() == 12 && unit == Unit::centimetre);
    std::cout << "length = " << length.value() << " cm\n";
    try {
        const Length invalid{-1};
        std::cout << invalid.value() << '\n';
        // 若负值意外构造成功，返回失败；正常路径应进入下面的异常处理。
        return 1;
    } catch (const std::invalid_argument&) {
        std::cout << "negative length rejected\n";
    }
}
