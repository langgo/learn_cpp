#include "math.hpp"

int main()
{
    // 通过退出状态报告结果，Release 下也会执行检查。
    return add_one(41) == 42 && add_one(-1) == 0 ? 0 : 1;
}
