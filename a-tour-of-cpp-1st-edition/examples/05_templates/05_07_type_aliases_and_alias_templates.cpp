// 对应《A Tour of C++》§5.7，原书第 67—68 页。
// 来源说明：别名对照：std::map/vector 代替原书 Map/Vector 草图；原别名片段见文档。
// 学习重点：普通别名、依赖类型名称与部分绑定的别名模板。
// 最低标准：C++11。别名不创建新类型；别名模板可以固定部分参数。
#include <cassert>
#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include <type_traits>
#include <vector>

// value_type 是容器公开的元素类型；C++11 中 typename 指明该依赖名称是类型。
template<typename Container>
using ElementType = typename Container::value_type;

// 别名模板固定键类型为 string，只留下值类型供调用者选择；不会产生新的包装类型。
template<typename Value>
using StringMap = std::map<std::string, Value>;

template<typename Container>
std::vector<ElementType<Container>> copy_elements(const Container& container)
{
    // 从源容器的迭代器范围拷贝构造结果，元素类型通过别名取得；结果拥有自己的元素。
    return std::vector<ElementType<Container>>{container.begin(), container.end()};
}

int main()
{
    // size_t 的底层无符号整数类型与宽度由实现决定；使用别名表示标准大小类型，无需猜测位宽。
    using Count = std::size_t;
    // 三个编译期断言分别验证普通别名、元素类型查询与固定模板实参，不需要运行期类型转换。
    static_assert(std::is_same<Count, std::size_t>::value, "same type");
    static_assert(std::is_same<ElementType<std::vector<int>>, int>::value, "element type");
    static_assert(std::is_same<StringMap<int>, std::map<std::string, int>>::value, "bound key");
    const std::vector<int> numbers{2, 3};
    const auto copied = copy_elements(numbers);
    StringMap<int> counts{{"cpp", 2}, {"templates", 3}};
    const Count size = copied.size();
    // 断言检查拷贝结果的元素数量和值，别名本身没有改变容器的存储行为。
    assert(size == 2 && copied[1] == 3);
    std::cout << "copied size=" << size << '\n';
    // map::at 查询已存在的键，缺失时抛异常；它不会像 operator[] 那样补入默认值。
    std::cout << "cpp=" << counts.at("cpp") << '\n';
}
