/*
文件：examples/05_classes/05_05_02_dynamic_cast_pointer_and_reference_failures.cpp
示例：运行期下行转换的指针与引用失败形式
作用：先把 Shape 指针转换成 Smiley 并调用 wink()，再让它指向普通 Circle，比较指针和引用转换失败的结果。
知识点：
  - dynamic_cast 检查对象的实际类型，本例的虚析构让 Shape 支持运行期检查。
  - 指针转换失败返回 nullptr，引用转换失败抛出 bad_cast。
  - 转换只是换一种类型访问原对象，不复制对象，也不改变谁负责释放。
背景与标准：
  对应《A Tour of C++》第三版 §5.5.2；书内第 67 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// Shape 有虚析构，运行时可以检查实际派生类型，也能通过 Shape 指针正确删除对象。
class Shape { public: virtual ~Shape() = default; };

class Circle : public Shape {};

class Smiley final : public Circle {
public:
    void wink() const { std::cout << "wink\n"; }
};

int main() {
    Smiley smiley;
    Circle circle;
    Shape* shape = &smiley; // 指针只是指向原对象，不负责删除它；使用期间对象必须保持存活。

    // shape 指向的实际对象是 Smiley，所以运行时转换检查通过。
    auto* face = dynamic_cast<Smiley*>(shape);

    assert(face != nullptr);

    if (face) { face->wink(); }
    shape = &circle;
    const bool normal_alternative = dynamic_cast<Smiley*>(shape) == nullptr;

    assert(normal_alternative);

    std::cout << "pointer mismatch=" << std::boolalpha << normal_alternative << '\n';

    bool rejected = false;

    // shape 现在指向普通 Circle；引用不能返回空值，转换失败会抛出异常。
    try { (void)dynamic_cast<Smiley&>(*shape); }
    catch (const std::bad_cast&) { rejected = true; }

    assert(rejected); // 需要把类型不匹配视为错误时，可以用引用转换报告失败。

    std::cout << "reference mismatch=" << rejected << '\n';
}
