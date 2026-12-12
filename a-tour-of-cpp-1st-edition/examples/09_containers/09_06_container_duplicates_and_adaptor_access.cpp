// 最低标准：C++11
// 对应《A Tour of C++》§9.6，原书第 103—104 页。
// 并列比较序列、有序及无序关联容器、适配器和专用类型。
#include <array>
#include <cassert>
#include <bitset>
#include <deque>
#include <forward_list>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>

int main()
{
    // 序列容器保留三个元素及其顺序，包括重复值；vector 的普通元素连续存储。
    const std::vector<int> vector{2, 1, 2};
    // list 是双向链表；forward_list 是 C++11 的单向链表，适合较少元素的序列。
    // 链表的空对象大小与节点布局取决于实现，不断言原书示意的一个机器字。
    const std::list<int> list{2, 1, 2};
    const std::forward_list<int> forward_list{2, 1, 2};
    // deque 支持随机访问和两端增长，但不保证所有元素连续。
    const std::deque<int> deque{2, 1, 2};
    // set/multiset 按比较关系排列键；set 去除等价键，multiset 保留重复键。
    // 此处整数的比较等价与 == 一致，一般用户类型却不一定一致。
    const std::set<int> set{2, 1, 2};
    const std::multiset<int> multiset{2, 1, 2};
    // map/multimap 另保存映射值，是否重复只看键；multi 版本允许同键不同值。
    const std::map<int, int> map{{1, 10}, {2, 20}};
    const std::multimap<int, int> multimap{{1, 10}, {1, 11}, {2, 20}};
    // 无序系列用哈希与相等比较，不维持键序；multi 版本保留相等键的多个元素。
    const std::unordered_map<int, int> unordered_map{{1, 10}, {2, 20}};
    const std::unordered_multimap<int, int> unordered_multimap{
        {1, 10}, {1, 11}, {2, 20}
    };
    const std::unordered_set<int> unordered_set{2, 1, 2};
    const std::unordered_multiset<int> unordered_multiset{2, 1, 2};
    // forward_list 不提供 size；distance 必须逐节点前进，计算长度为线性成本。
    std::cout << "sequence sizes: " << vector.size() << ' ' << list.size()
              << ' ' << std::distance(forward_list.begin(), forward_list.end())
              << ' ' << deque.size() << '\n';
    std::cout << "ordered sizes: " << set.size() << ' ' << multiset.size()
              << ' ' << map.size() << ' ' << multimap.size() << '\n';
    std::cout << "unordered sizes: " << unordered_map.size() << ' '
              << unordered_multimap.size() << ' ' << unordered_set.size()
              << ' ' << unordered_multiset.size() << '\n';
    assert(set.size() == 2 && multiset.count(2) == 2);

    // 适配器只暴露特定访问规则：queue 先进先出，stack 后进先出。
    // priority_queue 默认访问最大值；这里的输出不是完整排序结果。
    std::queue<int> queue;
    std::stack<int> stack;
    std::priority_queue<int> priority_queue;
    for (int value : {2, 1, 3}) {
        queue.push(value);
        stack.push(value);
        priority_queue.push(value);
    }
    std::cout << "adaptor access: " << queue.front() << ' ' << stack.top()
              << ' ' << priority_queue.top() << '\n';
    // array 长度是类型的一部分，不能动态增长；bitset 表示固定数量的位而非 int 元素。
    // bitset<4>{5} 把整数 5 的低四位显示为 0101，最低位的下标是 0。
    const std::array<int, 3> array{{2, 1, 2}};
    const std::bitset<4> bits{5};
    std::cout << "array size: " << array.size() << ", bits: " << bits << '\n';
}
