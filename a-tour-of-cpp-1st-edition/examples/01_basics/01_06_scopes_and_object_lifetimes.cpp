// 对应《A Tour of C++》§1.6，原书第 8 页。
// 来源说明：所有权对照：用 unique_ptr 与析构输出说明生命周期；原书 Hume 片段见文档。
// 教学重点：名字的作用域与对象生命周期不同；动态对象不随创建它的块自动销毁。

#include <cassert>
#include <iostream>
#include <memory>
#include <string>

// version 属于命名空间作用域，具有静态存储期；通过 records::version 查找。
namespace records {
const int version{1};
}

struct Record {
    // name 属于类作用域；每个 Record 对象保存自己的字符串成员。
    std::string name;

    // 构造函数用成员初始化列表复制字符串；成员在进入函数体前已初始化。
    explicit Record(const std::string& value) : name{value}
    {
        std::cout << "construct " << name << '\n';
    }

    // 析构函数在对象销毁时执行；其函数体结束后再销毁 name 成员。
    ~Record()
    {
        std::cout << "destroy " << name << '\n';
    }
};

// argument 是函数调用的局部参数；motto 是局部对象，离开 show 时销毁。
void show(int argument)
{
    const std::string motto{"Who dares win"};
    std::cout << "local argument = " << argument << ", motto = " << motto << '\n';
}

int main()
{
    std::cout << "namespace version = " << records::version << '\n';
    show(7);
    // owner 在外层块中默认初始化为空；它是局部的拥有者，与动态 Record 对象是两个不同的对象。
    std::unique_ptr<Record> owner;
    {
        // local 是内层块的自动对象，离开这个块时执行其析构函数。
        Record local{"local"};
        // new 创建无名动态对象，reset 接管它；外层 owner 的寿命覆盖内层块。
        owner.reset(new Record{"dynamic"});
        assert(local.name == "local");
    }
    // new 创建的对象仍然存在；离开内层块只销毁 local。
    std::cout << "after block: " << owner->name << '\n';
    // 无参数 reset 释放当前对象并置空；这里调用 delete，触发 dynamic 的析构。
    owner.reset();
}
