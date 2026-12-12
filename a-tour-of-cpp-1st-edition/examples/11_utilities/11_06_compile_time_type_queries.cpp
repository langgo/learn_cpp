// 对应《A Tour of C++》§11.6（Type Functions）；原书第 128 页。
// 重点：在编译期查询类型性质，并区分对象字节数、值位数和浮点范围。

#include <cassert>
#include <iostream>
#include <limits>
#include <type_traits>

int main()
{
    // sizeof 是编译期字节数；每字节位数由 CHAR_BIT 描述。
    constexpr auto int_bytes = sizeof(int);
    static_assert(int_bytes >= 1, "object size is positive");
    // 浮点 min 是最小正正规值，不是最负值或最小非正规值。
    constexpr auto minimum_normal = std::numeric_limits<float>::min();
    // make_unsigned 产生类型，不执行数值转换。
    using UnsignedInt = std::make_unsigned<int>::type;
    // digits 不含符号位；检查标准要求的 int 最小范围。
    static_assert(std::numeric_limits<int>::digits >= 15, "required int value bits");
    // 谓词 value 可用于 static_assert，检查类型变换。
    static_assert(std::is_unsigned<UnsignedInt>::value, "unsigned result required");
    // 检查 min 为正，不依赖具体浮点输出格式。
    assert(minimum_normal > 0.0F);
    std::cout << "int meets minimum width=true\n";
    std::cout << "unsigned transform=" << std::boolalpha << std::is_unsigned<UnsignedInt>::value << '\n';
    std::cout << "float minimum is positive=" << (minimum_normal > 0.0F) << '\n';
}
