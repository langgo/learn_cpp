// 对应《A Tour of C++》§4.7，建议；原书第 56 页。
// 来源说明：补充示例：原书 Advice 没有 Scores 程序，本代码应用具体容器和非成员运算建议。
// 组合本章建议：容器封装资源、只读接口、非成员运算与默认值语义。
// 最低所需标准：C++11。
#include <cassert>
#include <initializer_list>
#include <iostream>
#include <numeric>
#include <vector>

class Scores {
public:
    // C++11 初始化列表提供元素式构造，成员 vector 复制列表并独立拥有存储。
    Scores(std::initializer_list<int> values) : values_{values} {}
    // 只读接口从整数初值开始累加；本例分数及累计结果保持在 int 可表示范围内。
    int total() const { return std::accumulate(values_.begin(), values_.end(), 0); }
    Scores& operator+=(const Scores& other) {
        // 自追加时来源与目标是同一容器；不能直接把本容器迭代器区间交给自己的 insert。
        if (this == &other) {
            // 先复制出独立来源，再追加，避免来源迭代器随目标修改失效或违反 insert 的要求。
            const auto duplicate = values_;
            values_.insert(values_.end(), duplicate.begin(), duplicate.end());
        } else {
            values_.insert(values_.end(), other.values_.begin(), other.values_.end());
        }
        // 成员复合赋值需要直接改表示，返回当前对象引用，供非成员加法复用。
        return *this;
    }
private:
    // 资源完全由成员管理；默认析构、复制、移动符合此值类型语义，不需要手写一整组。
    std::vector<int> values_;
};

// 非成员对称运算按值取得可修改的左副本，右侧只借用；结果不改变原操作数。
Scores operator+(Scores left, const Scores& right) { return left += right; }

int main() {
    const Scores first{1, 2};
    const Scores second{3, 4};
    const Scores combined = first + second;
    // 验证原对象保持原值，合并结果包含两侧分数；不依赖表示或某次分配策略。
    assert(first.total() == 3 && combined.total() == 10);
    std::cout << "first=" << first.total() << '\n';
    std::cout << "second=" << second.total() << '\n';
    std::cout << "combined=" << combined.total() << '\n';
}
