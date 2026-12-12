// 对应《A Tour of C++》第三版 §5.5.2；书内第 67 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Shape { public: virtual ~Shape() = default; };
class Circle : public Shape {};
class Smiley final : public Circle {
public:
    void wink() const { std::cout << "wink\n"; }
};

int main() {
    Smiley smiley;
    Circle circle;
    Shape* shape = &smiley; // 借用指针不拥有对象。
    auto* face = dynamic_cast<Smiley*>(shape);
    assert(face != nullptr);
    if (face) { face->wink(); }
    shape = &circle;
    const bool normal_alternative = dynamic_cast<Smiley*>(shape) == nullptr;
    assert(normal_alternative);
    std::cout << "pointer mismatch=" << std::boolalpha << normal_alternative << '\n';
    bool rejected = false;
    try { (void)dynamic_cast<Smiley&>(*shape); }
    catch (const std::bad_cast&) { rejected = true; }
    assert(rejected); // 引用转换适用于类型必须匹配的场景。
    std::cout << "reference mismatch=" << rejected << '\n';
}
