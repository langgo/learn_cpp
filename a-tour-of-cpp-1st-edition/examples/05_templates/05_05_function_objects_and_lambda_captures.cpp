// 对应《A Tour of C++》§5.5，原书第 64—66 页。
// 来源说明：策略补全：保留42、Backus与45度，名称和计数类型调整，另验证捕获差异与安全输入。
// 学习重点：策略对象、lambda 捕获及所指对象的通用遍历。
// 最低标准：C++11。函数对象保存策略；遍历与具体操作分开。
#include <cassert>
#include <cstddef>
#include <iostream>
#include <list>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

// 函数对象把阈值保存为状态，通过 operator() 提供谓词；不需要全局变量传递策略。
template<typename T>
class LessThan {
public:
    explicit LessThan(const T& value) : value_(value) {}
    bool operator()(const T& value) const { return value < value_; }
private:
    // 本例在构造时复制整数或字符串阈值；调用方后来修改原变量，不会改变已保存的阈值。
    const T value_;
};

// 容器遍历与判定规则分别参数化；算法只要求谓词可调用且结果可作条件。
template<typename Container, typename Predicate>
std::size_t count_matching(const Container& container, Predicate predicate)
{
    std::size_t count = 0;
    for (const auto& element : container)
        // 调用小型函数对象为内联提供条件，但模板和 operator() 并不保证编译器一定内联。
        if (predicate(element)) ++count;
    return count;
}

class Shape {
public:
    explicit Shape(int id) : id_(id) {}
    // 绘制只读取形状状态，旋转修改同一对象；操作收到对象引用时无需复制形状。
    void draw() const { std::cout << "shape=" << id_ << ", angle=" << angle_ << '\n'; }
    void rotate(int angle) { angle_ += angle; }
private:
    int id_;
    int angle_ = 0;
};

template<typename Container, typename Operation>
void for_all(Container& container, Operation operation)
{
    // 元素指针非空是本算法的调用前提，assert 只在启用断言时检查；解引用后统一传递 Shape&。
    for (auto& pointer : container) {
        assert(pointer); // 本示例的元素必须指向对象。
        operation(*pointer);
    }
}

int main()
{
    const std::vector<int> numbers{10, 42, 50};
    // 字符串谓词使用字典序，统计严格小于阈值的名字，等于 Backus 的元素不计入。
    const std::list<std::string> names{"Ada", "Backus", "Turing"};
    assert(count_matching(numbers, LessThan<int>{42}) == 1);
    std::cout << "below 42=" << count_matching(numbers, LessThan<int>{42}) << '\n';
    std::cout << "before Backus="
              << count_matching(names, LessThan<std::string>{"Backus"}) << '\n';

    int threshold = 42;
    // 引用捕获观察 threshold 本身；这个 lambda 必须在 threshold 的生命周期内使用。
    const auto by_reference = [&threshold](int value) { return value < threshold; };
    // 按值捕获保存创建时的阈值 42；原书单变量复制捕获的正确语法是 [threshold]，不是 [=threshold]。
    const auto by_value = [threshold](int value) { return value < threshold; };
    // 修改外部阈值后，引用捕获看到 60，复制捕获仍比较 42，因此两种统计结果不同。
    threshold = 60;
    std::cout << "reference=" << count_matching(numbers, by_reference)
              << ", value=" << count_matching(numbers, by_value) << '\n';

    std::istringstream input{"1 2"};
    std::vector<std::unique_ptr<Shape>> shapes;
    // 读取成功后才加入形状；流结束或失败时不使用未成功读取的 id。
    for (int id; input >> id;)
        // 先构造拥有 Shape 的 unique_ptr 临时对象，再交给容器；容器扩容抛异常时资源也有所有者。
        // 保留 C++11 写法；C++14 起可用 make_unique 完成同类构造。
        shapes.push_back(std::unique_ptr<Shape>{new Shape{id}});
    // 用无捕获 lambda 指定一次操作，复用同一遍历函数完成绘制与旋转。
    for_all(shapes, [](Shape& shape) { shape.draw(); });
    for_all(shapes, [](Shape& shape) { shape.rotate(45); });
    // 同一个遍历函数也适用于借用指针，所有权仍保留在 shapes 中。
    std::vector<Shape*> borrowed;
    // get() 不转移所有权；借用指针仅在 shapes 中对应对象仍存活时有效。
    for (const auto& shape : shapes) borrowed.push_back(shape.get());
    for_all(borrowed, [](Shape& shape) { shape.draw(); });
}
