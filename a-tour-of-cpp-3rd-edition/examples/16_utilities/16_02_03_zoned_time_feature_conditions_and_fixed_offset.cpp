/*
文件：examples/16_utilities/16_02_03_zoned_time_feature_conditions_and_fixed_offset.cpp
示例：检查时区接口支持，再显示同一时刻在当地的时间
作用：查询哥本哈根和当前时区，把固定的系统时间点分别显示为当地时间；接口不可用时，单独演示加减一小时固定偏移的往返。
知识点：
  - zoned_time 按指定时区显示同一时刻；换时区不会改变这个时刻本身。
  - 使用时区接口要有库支持和可用数据库；功能宏只决定编译哪一段代码。
  - local_time 保存当地时间，sys_time 保存系统时间；固定加一小时的示例不处理夏令时。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.2.3（Time Zones）；书页 215。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>
#include <version>

import std;

int main()
{
    using namespace std::chrono;
    using namespace std::chrono_literals;
    const sys_seconds instant = sys_days{year{2021}/November/27} + 21h + 36min + 8s;
#if defined(__cpp_lib_chrono) && __cpp_lib_chrono >= 201907L && !defined(_LIBCPP_HAS_NO_TIME_ZONE_DATABASE) && (!defined(_LIBCPP_HAS_TIME_ZONE_DATABASE) || _LIBCPP_HAS_TIME_ZONE_DATABASE)
    // 实际 C++20 时区 API：需要标准库时区支持以及可用的 IANA 数据库。
    try {
        // 返回地址指向数据库里的时区对象，不需要自己删除；查询失败时进入下方异常处理。
        const auto* copenhagen = locate_zone("Europe/Copenhagen");
        const zoned_time local{copenhagen, instant};
        const zoned_time system_local{current_zone(), instant};
        std::cout << std::format("Copenhagen={:%F %T %Z}\n", local);
        std::cout << std::format("current={:%F %T %Z}\n", system_local);
        assert(local.get_sys_time() == instant); // 更换时区不会改变所表示的时间点。
    } catch (const std::runtime_error& error) {
        std::cout << "TZdb unavailable: " << error.what() << '\n';
        return 2;
    }
#else
    std::cout << "TZdb API unavailable; fixed-offset illustration\n";

    // 教学用固定偏移，不是 zoned_time，也不查询夏令时或历史规则。
    // 这里只手工加上一小时得到当地时间，再减回去；没有查询真实时区规则。
    const local_seconds fixed_local{instant.time_since_epoch() + 1h};
    const sys_seconds recovered{fixed_local.time_since_epoch() - 1h};

    assert(recovered == instant);

    std::cout << std::format("sys={:%F %T}\nfixed +01:00={:%F %T}\n", instant, fixed_local);
#endif
}
