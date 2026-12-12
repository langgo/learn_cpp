// 对应《A Tour of C++》第 3 版 §16.2.3（Time Zones）；书页 215。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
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
    const local_seconds fixed_local{instant.time_since_epoch() + 1h};
    const sys_seconds recovered{fixed_local.time_since_epoch() - 1h};
    assert(recovered == instant);
    std::cout << std::format("sys={:%F %T}\nfixed +01:00={:%F %T}\n", instant, fixed_local);
#endif
}
