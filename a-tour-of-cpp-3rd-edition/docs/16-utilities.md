# 16 工具组件（Utilities）

本章依据《A Tour of C++》第 3 版第 16 章。
书页 213—226，PDF 第 226—239 页。
原文以 C++20 为背景。涉及 C++23 的补充或需要纠正的规则时，另行说明。

每个原编号节都有独立源文件，完整程序的执行代码与源码一致。文档保留简短出处，源码另有用途说明。

示例保留 `import std;`；宏所需头文件仍显式包含。
语言从 C++20 开始支持模块；标准库 `std` 模块从 C++23 开始提供。
头文件策略见[附录 A.3](20-module-std.md#a3-使用头文件use-headers)。

本章运行补充使用 `import std;`，可通过 CMake 逐个构建。
输出来自实际 C++23 运行；变化值和未运行分支在对应节标明。

在本教程目录中运行以下完整命令。
其他示例可替换源文件路径和输出文件名。

```bash
cmake -B build
cmake --build build --target 16_01_small_utilities_composed_in_validation
ctest --test-dir build --output-on-failure -R "^(16_01_small_utilities_composed_in_validation)$"
```

章首题句（原书引语）：乐于消磨的时间，并不是浪费的时间。—— Bertrand Russell

## 16.1 引言（Introduction）

原书：书页 213—214，PDF 第 226—227 页。

“工具组件”不是严格的语言分类。
本章收录用途广泛、又不适合归入前面章节的类型和函数。
它们经常被用来完成更大的功能，例如检查输入、测量耗时或保存回调。

下面用二元组保存上下限，用时长写明秒数，再用函数检查输入是否在区间内。
有用的库接口不必复杂，库也不必是大型系统。

完整模块补充：C++23；不含模块导入：C++14。[独立示例](../examples/16_utilities/16_01_small_utilities_composed_in_validation.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.1（Introduction）；书页 213。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
#include <cassert>

import std;

int main()
{
    auto limit = std::make_pair(std::chrono::seconds{2}, std::chrono::seconds{5});

    // lambda 内部保存了一份 limit，即使原二元组销毁，这份区间仍能使用。
    std::function<bool(std::chrono::seconds)> accepts = [limit](auto duration) {
        return limit.first <= duration && duration <= limit.second;
    }; // 把秒数、区间和函数放在一起，就能判断输入是否在范围内。

    assert(accepts(std::chrono::seconds{3}) && !accepts(std::chrono::seconds{8}));

    std::cout << "3s=" << accepts(std::chrono::seconds{3})
              << " 8s=" << accepts(std::chrono::seconds{8}) << '\n';
}
```

实际输出：

```text
3s=1 8s=0
```

## 16.2 时间（Time）

原书：书页 214—214，PDF 第 227—227 页。

`<chrono>` 分别用类型保存某个时刻、相隔多久、日期和时区。
时钟测量时间，日历与时区则把时间点转换为日常使用的表达方式。

| 组件 | 用途 |
|---|---|
| 时钟、`time_point`、`duration` | 取得时间点，计算间隔与时间单位 |
| `day`、`month`、`year`、`weekday` | 表达日历日期及星期 |
| `time_zone`、`zoned_time` | 表达各地的时间规则与本地时间 |

时钟与时长自 C++11 提供。
本章的日历类型和时区接口从 C++20 开始提供。
下面用日精度时间点计算跨越闰日的日期。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/16_utilities/16_02_time_points_duration_and_calendar.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.2（Time）；书页 214。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

int main()
{
    using namespace std::chrono;

    // sys_days 按天记录时刻；2024 年有 2 月 29 日，加两天时会经过这一天。
    const sys_days first{year{2024}/February/28};
    const auto second = first + days{2}; // 时间点加时长得到另一个时间点。
    const year_month_day date{second};

    assert(date == year{2024}/March/1);

    std::cout << std::format("date={:%F} elapsed={} days\n", date, (second - first).count());

    // 两天可以完整换算成 48 小时；把较细单位换成较粗的整数单位时，零头可能被丢掉。
    const auto elapsed = duration_cast<hours>(second - first);

    std::cout << "hours=" << elapsed.count() << '\n';
}
```

实际输出：

```text
date=2024-03-01 elapsed=2 days
hours=48
```

### 16.2.1 时钟（Clocks）

原书：书页 214—214，PDF 第 227—227 页。

**原书计时（第 214 页）：**do_work 代表要测量的工作。

```cpp
import std;
using namespace std;
using namespace std::chrono;
void do_work();
void user()
{
    auto t0 = system_clock::now();
    do_work();
    auto t1 = system_clock::now();
    cout << t1 - t0 << "\n";
    cout << duration_cast<milliseconds>(t1 - t0).count() << "ms\n";
    cout << duration_cast<nanoseconds>(t1 - t0).count() << "ns\n";
}
```

书中 `2ms`、`2022300ns` 等数字是作者的测量示意。
下方改用 steady_clock 是测量间隔的补充建议，不更改 system_clock 的原例入口。

时钟的 `now()` 返回 `time_point`。
同一时钟的两个时间点相减，得到 `duration`。
时钟每个计数单位有多长、能分清多短的间隔，由时钟类型和具体实现决定。

原文用 `system_clock` 测量操作耗时。
它记录系统日期时间，系统校时后可能突然前进或后退。
测量耗时时，通常用不会倒退的 `steady_clock`，也叫单调时钟。

`duration_cast` 把间隔转换为指定单位。
换成整数单位时，零头可能被丢掉，因此结果不一定是完整的耗时。
C++20 的时长流输出带单位，默认单位随时长类型变化。

性能结论必须测量，不能只猜测。
短时测量会受到缓存、调度、罕见事件和测量操作本身的影响。
应重复测量，并说明输入、优化选项和机器条件。

`std::chrono_literals` 提供 `ms`、`us` 等单位后缀。
原文用 `sleep_for(10ms + 33us)` 表达睡眠请求。
实际唤醒时刻可能更晚；本例只检查单位换算，不执行睡眠。

下面输出的纳秒值为本次运行记录，每次运行都可能变化。
断言只检查求和结果和确定的单位换算，不检查每次运行都会变化的耗时。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/16_utilities/16_02_01_clock_measurement_and_explicit_units.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.2.1（Clocks）；书页 214。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

int main()
{
    using namespace std::chrono;
    using namespace std::chrono_literals;
    std::vector<int> values(1000, 1);
    const auto first = steady_clock::now(); // 单调时钟适合测量间隔。
    const int sum = std::accumulate(values.begin(), values.end(), 0);
    const auto finish = steady_clock::now();

    // 换成纳秒只改变输出单位，不会提高时钟精度；短任务可能测得零，每次结果也可能不同。
    const auto elapsed = duration_cast<nanoseconds>(finish - first);

    assert(sum == 1000); // 不断言执行耗时或时钟分辨率。

    std::cout << "sum=" << sum << " measurement=" << elapsed.count() << "ns\n";

    // 毫秒加微秒时，结果使用能保留微秒的类型，因此不会丢掉额外的 33 微秒。
    const auto interval = 10ms + 33us;

    assert(duration_cast<microseconds>(interval).count() == 10033);

    std::cout << "requested=" << interval << " truncated="
              << duration_cast<milliseconds>(interval) << '\n';
}
```

实际输出：

```text
sum=1000 measurement=3125ns
requested=10033µs truncated=10ms
```

### 16.2.2 日历（Calendars）

原书：书页 214—215，PDF 第 227—228 页。

**原书日期操作（第 214—215 页）：**原表达式写 weekday(spring_day)。
C++20/23 中应经 `sys_days` 转换，这是必要补全。

```cpp
import std;
using namespace std;
using namespace std::chrono;
void user()
{
    auto spring_day = April/7/2018;
    cout << weekday{sys_days{spring_day}} << '\n';
    cout << format("{:%A}\n", weekday{sys_days{spring_day}});
    auto bad_day = January/0/2024;
    if (!bad_day.ok()) cout << bad_day << " is not a valid day\n";
    sys_days t = sys_days{February/25/2022};
    t += days{7};
    auto d = year_month_day(t);
    cout << d << '\n';
    cout << format("{:%B}/{}/{}\n", d.month(), d.day(), d.year());
}
static_assert(weekday{sys_days{April/7/2018}} == Saturday);
```

原书目标显示为 Sat / Saturday、2022-03-04、March/04/2022。
星期与月份名称受实际格式化环境影响。

日历类型分别保存年、月、日和星期。
用 `/` 组合字段，可写 `April/7/2018` 或 `2018y/April/7`。
后缀 `y` 用于区分年份与表示日号的整数。

标准名称为 `month`、`year_month_day`，首字母小写。
原文的 `Month`、`Year_month_day` 是说明中的大小写误写。

构造日期不自动拒绝无效组合。
`January/0/2024` 可构造，但 `ok()` 返回假。
通过计算或输入转换得到的日期，尤其需要检查。

先用 ok() 确认日期存在，再把它转成按天记录时刻的 `sys_days`。
加上 `days` 后可转回 `year_month_day`，处理跨月与闰年。
直接加 `months` 只改年月字段，可能留下不存在的日号，例如新月份没有原来的 31 号。

`format` 的 `%F` 表示 ISO 日期格式。
`%A` 表示完整星期名，`%B` 表示完整月份名。
名称可受区域设置影响；下面记录当前默认环境的英文输出。

不少日历运算可以在编译期完成。
原例的 2018 年 4 月 7 日为星期六，可用 `static_assert` 验证。
本例保留这个日期，并计算 2022 年 2 月 25 日之后一周。

标准提供公历基础，其他历法需要扩展。
原文提到儒略历、伊斯兰历与泰国历的实现经验。
这些经验不表示标准库内置了全部历法类型。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/16_utilities/16_02_02_calendar_validation_weekday_and_arithmetic.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.2.2（Calendars）；书页 214。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

int main()
{
    using namespace std::chrono;
    using namespace std::chrono_literals;
    const auto spring_day = April/7/2018;
    constexpr auto equivalent = 2018y/April/7;

    static_assert(weekday{sys_days{equivalent}} == Saturday);

    std::cout << std::format("{:%F} {:%A}\n", spring_day, weekday{sys_days{spring_day}});

    // 对象可以保存 0 号这类无效日期；这里只检查 ok()，不把它当作正常日期来计算。
    const auto invalid = January/0/2024;

    assert(!invalid.ok()); // 计算出的日期需要检查；构造本身不拒绝无效日期。

    std::cout << "January/0 valid=" << invalid.ok() << '\n';

    auto point = sys_days{February/25/2022};
    point += days{7}; // 转为日精度时间点后，跨月计算。

    // 先加七天，再读出年、月、日，结果就会正确进入下一个月。
    const year_month_day result{point};

    assert(result == year{2022}/March/4);

    std::cout << std::format("{:%F} {:%B}/{:%d}/{:%Y}\n", result, result, result, result);

    const auto leap_day = February/29/2024;

    assert(leap_day.ok());

    std::cout << "leap day valid=" << leap_day.ok() << '\n';
}
```

实际输出：

```text
2018-04-07 Saturday
January/0 valid=0
2022-03-04 March/04/2022
leap day valid=1
```

### 16.2.3 时区（Time Zones）

原书：书页 215—216，PDF 第 228—229 页。

**原书时区场景（第 216 页）：**先显示当前系统时间，再显示当前时区与哥本哈根时区。
以下用查询指针修正原书不可用的 time_zone 字符串构造。

```cpp
import std;
using namespace std;
using namespace std::chrono;
void user()
{
    auto tp = system_clock::now();
    cout << tp << '\n';
    zoned_time ztp{current_zone(), tp};
    cout << ztp << '\n';
    const time_zone* est = locate_zone("Europe/Copenhagen");
    cout << zoned_time{est, tp} << '\n';
}
```

原书 est 只是变量名，实际地区是哥本哈根，不是纽约。
书中的 2021-11-27 各时间是示意快照；当前时区和规则不得写死。
本机没有执行这组标准接口；下面只用固定加减一小时，演示同一时刻的不同写法。

同一个时间点，在不同地区可有不同的本地时间。
时区规则包括 UTC 偏移、夏令时和历史变化。
因此时区不是一个永远固定的偏移量。

`system_clock` 的系统时间与 UTC 基准相联系。
`time_zone` 保存地区的时间规则，`zoned_time` 用这些规则显示一个时刻。
`get_sys_time()` 返回对应的同一个系统时间点。

| 接口或名称 | 用途 |
|---|---|
| `locate_zone("Europe/Copenhagen")` | 从数据库查询命名时区 |
| `current_zone()` | 查询系统配置的当前时区 |
| `zoned_time{zone, instant}` | 按 zone 的规则显示 instant，不改变这个时刻 |
| `America/New_York` | IANA 纽约时区标识 |
| `Asia/Tokyo` | IANA 东京时区标识 |
| `Africa/Nairobi` | IANA 内罗毕时区标识 |

原文直接构造 `time_zone{"Europe/Copenhagen"}`。
标准公开接口不支持这种构造，应使用 `locate_zone`。
数据库通常取自 IANA；安装、更新和同步由实现及运维决定。

时区换算会涉及各地日期变化与夏令时结束时刻。
纽约月底的日期变化，以及纽约与新德里之间的时间换算，都应交给规则库处理。
夏令时调整时，有些当地时间会被跳过，有些会出现两次；转换时要决定如何处理。

要查询闰秒信息，可以使用 `get_leap_second_info` 等函数。
数据库只能报告已有知识，不能预知未来尚未公布的闰秒。
原文所说的“标准库知道”，不能理解为对未来事实的保证。

下面保留真实 `locate_zone`、`current_zone`、`zoned_time` 调用。
启用它们需要 C++20 时区实现及可访问的 IANA 数据库。
查询失败会抛 `runtime_error`；本例记录错误并返回 2。

Apple Clang 21 和 LLVM 20 的本机标准库均缺少这组接口。
当前只运行了明确标注的固定偏移演示，时区分支未执行。
演示只显示 `sys_time` 与 `local_time` 的关系，不模拟数据库。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/16_utilities/16_02_03_zoned_time_feature_conditions_and_fixed_offset.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.2.3（Time Zones）；书页 215。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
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
```

实际输出：

```text
TZdb API unavailable; fixed-offset illustration
sys=2021-11-27 21:36:08
fixed +01:00=2021-11-27 22:36:08
```

## 16.3 函数适配（Function Adaption）

原书：书页 216—216，PDF 第 229—229 页。

把一个操作交给算法前，要确认算法传来的参数能用来调用它。
算法通常写 `f(x)`，成员函数却要写 `x.member()` 或 `x->member()`；适配器负责接上这两种写法。
可以传入不同类型的函数、lambda 或函数对象，但它们都要接受算法给出的参数。

| 方式 | 适用场景 |
|---|---|
| lambda | 局部调整参数、捕获上下文或转接成员调用 |
| `mem_fn` | 把成员指针包装为普通可调用对象 |
| `function` | 固定参数和返回类型，保存不同的可复制函数对象 |

下面把 `Counter::add` 分别适配为绑定调用和成员调用。
保存的函数直接使用局部 counter；调用它时 counter 必须还在。

完整模块补充：C++23；不含模块导入：C++11。[独立示例](../examples/16_utilities/16_03_call_adaptation_and_stored_operation.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.3（Function Adaption）；书页 216。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

struct Counter {
    int value = 0;

    // 给计数加上 amount，再返回新值；相加结果不能超出 int 范围。
    int add(int amount) { value += amount; return value; }
};

int main()
{
    Counter counter;

    // lambda 直接使用 counter；调用 stored 时 counter 必须还在。
    auto bound_call = [&](int amount) { return counter.add(amount); };
    auto member_call = std::mem_fn(&Counter::add);
    std::function<int(int)> stored = bound_call; // 保存适配后的统一签名。
    const int first = stored(2);

    // member_call 没有保存 counter，调用时要把要修改的对象放在第一个参数。
    const int second = member_call(counter, 3);

    assert(first == 2 && second == 5);

    std::cout << "stored=" << first << " member=" << second << '\n';
}
```

实际输出：

```text
stored=2 member=5
```

### 16.3.1 lambda 适配器（Lambdas as Adaptors）

原书：书页 216—217，PDF 第 229—230 页。

算法以普通调用语法 `f(x)` 执行传入操作。
成员函数通常通过 `object.member()` 或 `pointer->member()` 调用。
lambda 可以直接适配这两种调用写法。

下面的 `for_each` 遍历形状指针，并调用虚函数 `draw()`。
指针必须非空，所指对象在整个算法调用期间保持存活。
示例中的指针都指向还在的局部对象，不负责删除它们。

完整模块补充：C++23；不含模块导入：C++11。[独立示例](../examples/16_utilities/16_03_01_lambda_adapts_polymorphic_member_calls.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.3.1（Lambdas as Adaptors）；书页 216。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>

import std;

struct Shape {
    virtual ~Shape() = default;

    virtual void draw() = 0;
};

struct Circle : Shape {
    int calls = 0;

    void draw() override { ++calls; std::cout << "circle\n"; }
};

struct Square : Shape {
    int calls = 0;

    void draw() override { ++calls; std::cout << "square\n"; }
};

int main()
{
    Circle circle;
    Square square;
    std::vector<Shape*> shapes{&circle, &square}; // 只使用还在的局部对象，不负责删除。

    // 两个指针都指向还在的局部对象；lambda 调用 draw() 时仍选择对应派生类的实现。
    std::for_each(shapes.begin(), shapes.end(), [](Shape* shape) {
        shape->draw(); // 算法调用 f(x)，lambda 转为 x->draw()。
    });

    assert(circle.calls == 1 && square.calls == 1);
}
```

实际输出：

```text
circle
square
```

### 16.3.2 成员函数适配（mem_fn()）

原书：书页 217—217，PDF 第 230—230 页。

`mem_fn(&Class::member)` 生成调用成员的函数对象。
第一个参数提供对象，后续参数交给成员函数。
对象引用、原始指针和符合要求的智能指针都可以作为该参数。

包装成员函数后，调用虚函数仍会选择对象实际类型对应的实现。
它只让外部能用普通函数的写法调用成员。

`mem_fn` 自 C++11 提供；更早的代码常使用成员适配器 `mem_fun`。
lambda 普及后，简单的调用适配也可以直接写成 lambda。
下面用同一个适配器调用对象、普通指针和智能指针中的成员。

完整模块补充：C++23；不含模块导入：C++14。[独立示例](../examples/16_utilities/16_03_02_mem_fn_objects_pointers_and_smart_pointers.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.3.2（mem_fn()）；书页 217。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
#include <cassert>

import std;

struct Shape {
    int calls = 0;

    virtual ~Shape() = default;

    virtual void draw() { ++calls; std::cout << "draw=" << calls << '\n'; }
};

int main()
{
    Shape local;
    std::vector<Shape*> shapes{&local};
    auto draw = std::mem_fn(&Shape::draw); // 调用虚函数时仍按对象的实际类型选择实现。
    std::for_each(shapes.begin(), shapes.end(), draw);
    draw(local); // 对象引用和指针都可作为第一个参数。
    auto owned = std::make_unique<Shape>();

    // draw 只使用 owned 指向的对象；调用结束后，删除对象仍由 owned 负责。
    draw(owned); // 同样适配可解引用的智能指针。

    assert(local.calls == 2 && owned->calls == 1);
}
```

实际输出：

```text
draw=1
draw=2
draw=1
```

### 16.3.3 函数包装（function）

原书：书页 217—217，PDF 第 230—230 页。

**原书包装签名（第 217 页）：**f1、f2、Shape::draw 由应用定义。

```cpp
import std;
using namespace std;
int f1(double);
int f2(string);
struct Shape { void draw(); };
void user()
{
    function<int(double)> fct1{f1};
    function fct2{f2}; // function<int(string)>
    function fct3 = [](Shape* p) { p->draw(); }; // function<void(Shape*)>
}
```

调用 fct3 的指针必须非空且对象存活。
下方 length/int 运算与空目标异常属于补充验证，保留原签名的区分。

`function<R(Args...)>` 保存可按该签名调用的对象。
目标可以是普通函数、lambda 或有调用运算符的类对象。
外部不用知道内部保存的具体函数对象类型，但参数和返回类型仍然固定；这叫类型擦除。

`function` 自 C++11 提供，类模板参数推导自 C++17 提供。
函数指针等目标可以推导签名；重载函数通常需先消除歧义。
它常用于回调、传递操作或保存可更换的行为。

保存进去的函数对象必须能复制，能接收指定参数，并返回要求的结果。
并非所有 lambda 都满足要求，例如捕获 `unique_ptr` 的闭包就不可复制。
可以检查 `function` 是否为空；调用空对象会抛出 `bad_function_call`。

包装可能引入间接调用和动态分配。
有些库能把小函数对象直接放在包装内部，这叫小对象优化；lambda 小也不保证一定免分配。
性能关键路径应测量具体目标与实现。

`function` 对象本身不会像普通同名函数那样形成重载集合。
需要多个 lambda 重载时，可用 §15.4.1 的 `Overloaded`。

原书预告的 `move_only_function` 已纳入 C++23。
它能保存只能移动、不能复制的函数对象，但仍可能动态分配内存。

调用前必须存在有效目标，可先用 `bool` 转换检查。
调用空 `move_only_function` 是未定义行为。
它不会像空 `function` 那样保证抛 `bad_function_call`。

基础示例先推导参数与返回类型，再换掉保存的函数，最后检查没有函数时的调用异常。
后面的补充源文件保留 C++23 标准接口与特性检测。
本机的两个标准库均未提供该接口，调用标准接口的分支未执行。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/16_utilities/16_03_03_function_erasure_deduction_and_empty_target.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.3.3（function）；书页 217。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
#include <cassert>

import std;

// 把字符数转成 int 返回；要得到完整长度，text.size() 不能超过 int 的最大值。
// 只读取 text，不保存引用，也不会检查长度是否超出范围。
int length(const std::string& text) { return static_cast<int>(text.size()); }

int main()
{
    std::function deduced{length}; // 推导出 int(const string&) 签名。
    std::function<int(int)> operation = [](int value) { return value * 2; };

    // 保存的是本次调用的整数结果；之后更换包装目标不会回溯改变 doubled。
    const int doubled = operation(3);
    operation = [](int value) { return value + 5; }; // 换一个函数对象，仍按 int(int) 调用。

    assert(deduced("fish") == 4 && doubled == 6 && operation(3) == 8);

    std::cout << "length=" << deduced("fish") << " double=" << doubled
              << " add=" << operation(3) << '\n';

    // 默认构造没有目标，空状态合法；只有尝试调用时才触发检查异常。
    std::function<void()> empty;
    try {
        empty(); // 空 function 调用抛 bad_function_call。
        return 1;
    } catch (const std::bad_function_call&) {
        std::cout << "empty target caught\n";
    }
}
```

实际输出：

```text
length=4 double=6 add=8
empty target caught
```

C++23 补充。[条件支持示例](../examples/16_utilities/16_03_03_cpp23_move_only_function_feature_conditions.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.3.3（function）；书页 217。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；实际接口另需支持 __cpp_lib_move_only_function 的标准库。
#include <cassert>
#include <version>

import std;

int main()
{
#if defined(__cpp_lib_move_only_function) && __cpp_lib_move_only_function >= 202110L
    // lambda 内部保存 unique_ptr，只能移动，不能复制。
    std::move_only_function<int()> operation{
        [owner = std::make_unique<int>(7)] { return *owner; }};

    // operation 已保存 lambda，可以调用；空 move_only_function 不能调用，C++23 下这样做是未定义行为。
    const int result = operation();

    assert(result == 7);

    std::cout << "move-only result=" << result << '\n';
#else
    std::cout << "std::move_only_function unavailable\n";
#endif
}
```

当前运行输出（只执行不支持提示分支）：

```text
std::move_only_function unavailable
```

## 16.4 类型函数（Type Functions）

原书：书页 217—218，PDF 第 230—231 页。

**原书类型选择（第 218 页）：**原文把 `template<typename T>` 印成 `typename<typename T>`，且 conditional_t 使用了圆括号。
补齐后的核心表达式为：

```cpp
template<typename T>
using Store = conditional_t<(sizeof(T) < storage_max), On_stack<T>, On_heap<T>>;
```

原名 max 在此改为预设阈值 storage_max，避免与 std::max 同名。
两种存储需提供同一接口；原条件是严格小于。
下方阈值 16 与 `<=` 是独立补充策略，不代表原书的边界选择。

原文另有如下调用分支，其中 alloc 是值而非类型，且把 f 额外作为参数传给自己：

```cpp
// 编译错误：invocable 需要类型参数，不能把 alloc 值作为第二参数。
template<typename F, typename... Args>
auto call(F f, Args... a, Allocator alloc)
{
    if constexpr (invocable<F, alloc, Args...>) return f(f, alloc, a...);
    else return f(f, a...);
}
```

修正应使用 `Allocator` 等类型作概念参数，目标调用为 `f(alloc,a...)` 或 `f(a...)`。
尾部非参数包会妨碍一般推导；下方把 allocator 放在参数包前。

编译时，可以询问一个类型有什么特点，也可以根据它得到另一个类型；这些工具称为类型函数。
用它们可以限制模板接受哪些类型，也可以选择存储方式或决定函数接收哪些参数。
这种技术常称为元编程（metaprogramming）。

| 工具 | 结果 |
|---|---|
| `sizeof(T)` | 对象所占字节数，字节宽度由实现决定 |
| `numeric_limits<float>::min()` | 最小正正规值，不是最小负值 |
| `is_arithmetic_v<T>` | 是否为内置算术类型 |
| `decltype(expression)` | 按表达式及语法规则取得类型 |
| `invoke_result_t<F,Args...>` | 按 `INVOKE` 规则调用后的结果类型 |
| `conditional_t<condition,T,U>` | 条件为真选 T，否则选 U |

`_v` 通常表示值，`_t` 通常表示类型别名。
concept 写出模板的使用条件，也可以当作 true 或 false 来检查。
这些命名是标准库约定，不是语言对后缀的要求。

下面按类型大小选择内嵌存储或动态存储。
“内嵌”是把数据直接放进对象的成员里；这个对象本身不一定在线程栈上。
两种存储提供同一 `get()` 接口。

原文还根据 `invocable` 选择是否向操作传递 allocator。
示例把 allocator 放在参数包前，让 Args... 位于函数参数列表末尾，以便从余下实参推导参数类型。
只向目标传递所需参数，不额外重复传入函数对象本身。

大部分标准库早于 concepts，仍保留传统 traits 接口。
选择工具前，先想清楚要检查的是类型有什么特点，还是某个调用能不能编译。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/16_utilities/16_04_type_functions_select_storage_and_call_signature.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.4（Type Functions）；书页 217。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

// 在对象里面保存一个 T，T 必须能用 {} 初始化；对象不一定放在线程栈上。
template<typename T>
class InlineStore {
public:
    T& get() { return value_; }

private:
    T value_{};
};

// 动态创建一个 T 并负责删除它，T 要能不带参数创建；创建时的异常继续交给调用者。
// get() 返回原对象的引用，对象删除后不能再用；移动后源对象为空，不能从它读取。
template<typename T>
class HeapStore {
public:
    T& get() { return *value_; }

private:
    std::unique_ptr<T> value_ = std::make_unique<T>();
};

// 阈值 16 是本示例的存储策略；sizeof 等于 16 也选择 InlineStore。
template<typename T>
using Store = std::conditional_t<(sizeof(T) <= 16), InlineStore<T>, HeapStore<T>>;
struct Allocator { int bonus = 2; };

// 函数能接收 allocator 就传给它，否则只传普通参数；被选中的写法必须能调用。
// 参数按原来的值类别传给目标函数；是否移动资源或保存参数，由目标函数决定。
// auto 推导返回一个值或 void，不保留引用；调用中的异常继续交给调用者。
template<typename Function, typename... Args>
auto call(Function&& function, Allocator& allocator, Args&&... args)
{
    // 编译时只保留选中的调用，另一个分支不生成这次调用的代码。
    if constexpr (std::invocable<Function, Allocator&, Args...>)
        return std::invoke(std::forward<Function>(function), allocator, std::forward<Args>(args)...);
    else
        return std::invoke(std::forward<Function>(function), std::forward<Args>(args)...);
}

int main()
{
    Store<char> small;

    // 这里创建的动态对象由 unique_ptr 负责删除；get() 的引用只能在对象还在时使用。
    Store<std::array<char, 128>> large;
    small.get() = 'A';
    large.get()[0] = 'B';

    static_assert(std::is_same_v<Store<char>, InlineStore<char>>);
    static_assert(std::is_same_v<Store<std::array<char, 128>>, HeapStore<std::array<char, 128>>>);

    Allocator allocator;
    const int plain = call([](int value) { return value * 2; }, allocator, 3);
    const int aware = call([](Allocator& state, int value) { return value + state.bonus; }, allocator, 3);

    assert(plain == 6 && aware == 5);

    std::cout << "storage=" << small.get() << large.get()[0]
              << " plain=" << plain << " allocator=" << aware << '\n';
}
```

实际输出：

```text
storage=AB plain=6 allocator=5
```

### 16.4.1 类型谓词（Type Predicates）

原书：书页 218—220，PDF 第 231—233 页。

**原书约束与复制（第 219—220 页）：**`complex` 是作者的示意类，不是重定义 std::complex。

```cpp
template<typename Scalar>
class complex_checked {
    static_assert(is_arithmetic_v<Scalar>, "Sorry, I support only complex of arithmetic types");
    Scalar re, im;
};
template<typename T>
concept Arithmetic = is_arithmetic_v<T>;
template<Arithmetic Scalar>
class complex_constrained { Scalar re, im; };
```

两个原示例都命名 complex，这里为并列验证区分名称。
原复制例 cpy1 的对象和操作保持如下，纠正 memcpy 的参数方向。

```cpp
template<class T>
void cpy1(T* first, T* last, T* target)
{
    if constexpr (is_trivially_copyable_v<T>) {
        if (first != last) memcpy(target, first, (last - first) * sizeof(T));
    } else {
        while (first != last) *target++ = *first++;
    }
}
```

输入范围必须真实存在；输出要已有足够多的对象，输入与输出不能重叠。
空范围不调用 memcpy；下方 array 包装进一步把容量放入类型。

`<type_traits>` 可以在编译时回答“这个类型是不是整数”“能不能复制”等问题，返回 true 或 false；这些检查叫类型谓词。
表中的 T、U 为类型，A 为参数类型包。
下表保留原表的全部项目，并修正接口写法与含义。

| 谓词 | 检查内容 |
|---|---|
| `is_void_v<T>` | 是否为 void 类型 |
| `is_integral_v<T>` | 是否为整数类型，包含 bool 与字符类型 |
| `is_floating_point_v<T>` | 是否为浮点类型 |
| `is_class_v<T>` | 是否为非联合类类型 |
| `is_function_v<T>` | 是否为函数类型，不含函数指针或函数对象 |
| `is_arithmetic_v<T>` | 是否为整数或浮点类型 |
| `is_scalar_v<T>` | 算术、枚举、指针、成员指针或 nullptr 类型 |
| `is_constructible_v<T,A...>` | 能否按参数列表构造 T |
| `is_default_constructible_v<T>` | 能否无显式参数构造 T |
| `is_copy_constructible_v<T>` | 能否从 `const T&` 构造 T |
| `is_move_constructible_v<T>` | 能否从 `T&&` 构造 T，可能实际复制 |
| `is_assignable_v<T,U>` | 能否给 T 表达式赋 U，常用 `T&` 检查 |
| `is_trivially_copyable_v<T>` | 能否直接复制对象的内存字节，即可平凡复制；只有一个类型参数 |
| `is_same_v<T,U>` | 两个类型是否相同 |
| `is_base_of_v<T,U>` | T、U 为同一个非联合类，或 T 为 U 的基类 |
| `is_convertible_v<T,U>` | 能否隐式从 T 转换到 U |
| 原表 `is_iterator_v<T>` | 标准没有这个检查；用迭代器 concepts 写出所需操作 |
| `is_invocable_v<T,A...>` | 能否用参数 A... 调用 T；成员指针等按 `INVOKE` 规则处理 |
| `has_virtual_destructor_v<T>` | 是否具有虚析构函数 |

原表 `is_trivially_copyable_v<T,U>` 的参数数量错误。
`is_base_of` 所说的同型，是 T 和 U 为同一个类型。
有基类关系，不代表派生类指针一定能转成基类指针；私有继承或多个同名基类都可能阻止转换。

只声明、还没完整定义的类不能随意交给所有 traits；部分检查要求先看到完整类型。

传统代码可在模板内用 `static_assert` 拒绝类型。
C++20 可以用 concept 把条件写在模板入口，让调用者提前看到要求。
标准没有 `std::arithmetic`，可定义自己的 `Arithmetic`。

仅按内置类型分类，会排除具有相应操作的用户类型。
需要支持这类类型时，应基于实际运算和结果要求定义 concept。
原文的 `Number<T,U> && Number<U,T>` 示意这种扩展方向。

查清元素类型后，还能决定用哪种复制方法。
下面对可平凡复制的元素直接复制内存字节，对其他元素逐项赋值。
两个数组必须不重叠、容量相同，且目标对象必须已经存在。

原文 `memcpy(first,target,...)` 把源与目标写反。
正确顺序为目标、源、字节数。
类型支持字节复制，不代表任意地址都能复制；仍要检查长度、是否重叠以及目标对象是否已经创建。

原文报告某些实现有约 50% 的改进，这只是当时的测量结果。
实际代码优先用标准算法，再测量是否需要专门优化。
手工分支增加维护成本，也可能不如库实现。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/16_utilities/16_04_01_type_predicates_concepts_and_safe_copy_branch.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.4.1（Type Predicates）；书页 218。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

template<typename T>
concept Arithmetic = std::is_arithmetic_v<T>;

// 只接受内置整数或浮点类型，实部和虚部使用同一种类型。
template<Arithmetic T>
struct Complex { T real; T imaginary; };

// 把 source 的元素复制到已经创建的 target；两个数组不能重叠。
// 不走字节复制分支的类型要支持从 const T& 赋值；途中抛异常时，已修改的元素不会恢复。
template<typename T, std::size_t Size>
void copy_values(const std::array<T, Size>& source, std::array<T, Size>& target)
{
    // 可平凡复制的元素按字节复制，其他类型逐项赋值。
    if constexpr (std::is_trivially_copyable_v<T>) {
        // 没有元素时不调用 memcpy，不把空数组的数据地址交给它。
        if constexpr (Size != 0) std::memcpy(target.data(), source.data(), Size * sizeof(T));
    } else {
        // 本例的字符串通过赋值维护内部资源，不能直接覆盖对象表示。
        for (std::size_t i = 0; i < Size; ++i) target[i] = source[i];
    }
}

int main()
{
    static_assert(Arithmetic<int> && !Arithmetic<std::string>);

    Complex<int> value{2, 3};
    std::array<int, 2> source{1, 2};
    std::array<int, 2> target{};
    copy_values(source, target);
    std::array<std::string, 2> words{"Ada", "Reg"};
    std::array<std::string, 2> copied{};
    copy_values(words, copied);

    assert(target == source && copied == words);

    std::cout << "arithmetic=" << value.real << ',' << value.imaginary
              << " copied=" << target[1] << ',' << copied[0] << '\n';
}
```

实际输出：

```text
arithmetic=2,3 copied=2,Ada
```

### 16.4.2 条件性质（Conditional Properties）

原书：书页 220—221，PDF 第 233—234 页。

**原书条件成员（第 220—221 页）：**先只对非联合类提供箭头访问。

```cpp
import std;
using namespace std;
template<typename T>
class Smart_pointer {
public:
    T& operator*() const;
    T* operator->() const requires is_class_v<T>;
};
template<typename T>
concept Class = is_class_v<T> || is_union_v<T>;
```

若要求也支持联合，可把条件改为 `requires Class<T>`。
这里仅声明了函数，没写怎样存储和删除对象；只看声明不能知道它是否负责删除。
下方用 unique_ptr 补齐拥有型实现。

模板可以根据 T 的类型，决定某个成员能不能调用。
下面设计一个仅对类和联合提供 `operator->` 的拥有型包装。
这是这个包装类自己选择的限制，其他智能指针不一定也这样限制。

`if constexpr` 位于函数体内，不能直接有条件地声明类成员。
C++20 可以在成员上写 `requires`，条件不满足时，这个成员就不能用于该调用。
`operator*` 则对本例所有有效 T 都可用。

`is_class_v<T>` 不包括联合。
需要包括联合时，可定义 `Class = is_class_v<T> || is_union_v<T>`。
没有名为 `std::Class` 的标准概念。

下面分别实例化标量和记录包装。
编译期检查确认：记录包装支持箭头操作，标量包装不支持。
删除对象仍由 `unique_ptr` 负责，包装类不用再写一套删除代码。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/16_utilities/16_04_02_constrained_arrow_operator.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.4.2（Conditional Properties）；书页 220。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

template<typename T>
concept Class = std::is_class_v<T> || std::is_union_v<T>;

// 接过 unique_ptr 删除对象的责任；可以保存空指针，但用 * 或访问成员前必须有对象。
// 返回地址和引用直接使用原对象；原对象被删除后，就不能继续访问。
template<typename T>
class SmartPointer {
public:
    explicit SmartPointer(std::unique_ptr<T> value) : value_{std::move(value)} {}

    T& operator*() const { return *value_; }

    // 只有类或联合类型能调用；返回原对象的地址，不会交出删除责任，也不检查是不是空指针。
    T* operator->() const requires Class<T> { return value_.get(); }

private:
    std::unique_ptr<T> value_;
};

// requires 只在编译时检查能不能这样调用，不会真的创建一个 T 来运行。
template<typename T>
concept HasArrow = requires(T value) { value.operator->(); };

struct Record { int value = 7; };

int main()
{
    SmartPointer<int> scalar{std::make_unique<int>(3)};
    SmartPointer<Record> object{std::make_unique<Record>()};

    static_assert(!HasArrow<SmartPointer<int>> && HasArrow<SmartPointer<Record>>);
    assert(*scalar == 3 && object->value == 7);

    std::cout << "dereference=" << *scalar << " arrow=" << object->value << '\n';
}
```

实际输出：

```text
dereference=3 arrow=7
```

### 16.4.3 类型生成器（Type Generators）

原书：书页 221—222，PDF 第 234—235 页。

**原书旧约束（第 221 页）：**未给出存储和释放细节，仅比较成员声明。

```cpp
// 编译错误：按此返回声明使用 -> 时，结果不是指针，也没有可继续调用的 operator->。
template<typename T>
class Smart_pointer {
    T& operator*();
    enable_if<is_class_v<T>, T&> operator->();
};
```

原书印刷的 `is_class v` 也应改为 `is_class_v`。
即使仅改为 enable_if_t，在类实例化时直接依赖 T，也可能让标量类整体失败。
下方成员模板把替换延迟到成员调用，并返回 T*；现代对照见 §16.4.2。

类型生成器把一种类型变成另一种，例如把 `const int&` 的引用去掉。
它们常用于库内部的存储、返回类型和调用接口。
下表保留原文十项，并补齐引用规则。

| 类型别名 | 结果与边界 |
|---|---|
| `remove_const_t<T>` | 去掉最外层的 const（顶层 const），不改变指针所指对象的 const |
| `add_const_t<T>` | 给类型最外层加 const；对引用这样做，不会把所引用对象变成 const |
| `remove_reference_t<T>` | 去掉左值或右值引用 |
| `add_lvalue_reference_t<T>` | 对可引用类型加 `&`，应用引用折叠 |
| `add_rvalue_reference_t<T>` | 对可引用类型加 `&&`，应用引用折叠 |
| `enable_if_t<b,T=void>` | b 为真时得到 T，为假时不存在该别名 |
| `conditional_t<b,T,U>` | b 为真选 T，否则选 U |
| `common_type_t<T...>` | 先处理引用、数组和函数等类型，再按条件表达式等规则得到公共类型；结果可能不存在 |
| `underlying_type_t<T>` | 枚举的底层类型；要求满足枚举类型前提 |
| `invoke_result_t<F,A...>` | 按 `INVOKE` 规则求调用结果；无法调用则无该类型 |

`void` 等不可引用类型加引用后仍为原类型。
`remove_reference` 处理 `T&` 和 `T&&`，不只是左值引用。
`common_type` 不搜索所有“可以共同转换到”的任意类型。

在 concepts 出现之前，常用 `enable_if` 去掉不满足条件的模板函数。
检查某个模板候选时，把类型代进去如果失败，可以去掉这个候选，继续找别的；这叫 SFINAE（替换失败不是错误）。
只有在允许 SFINAE 的模板检查位置才会去掉候选；其他位置失败仍会导致编译错误。

原文箭头例没有正确延迟替换，且返回类型写为 T 引用。
下面用成员模板 U 延迟替换，并返回 U 指针。
因此整数包装仍能创建，只是不能调用箭头成员。

现代代码优先使用前节的 `requires`，以更直接地表达条件。
理解旧代码时，再查相应的 SFINAE 规则。

完整模块补充：C++23；不含模块导入：C++17。[独立示例](../examples/16_utilities/16_04_03_type_generators_and_sfinae_member_template.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.4.3（Type Generators）；书页 221。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
#include <cassert>

import std;

enum class State : unsigned { ready = 3 };

// 接过 unique_ptr 删除对象的责任；空指针可以保存，但读取对象或成员前必须非空。
// 普通类类型可以用 ->，整数等类型仍可以用 * 读取。
template<typename T>
class LegacyPointer {
public:
    explicit LegacyPointer(std::unique_ptr<T> value) : value_{std::move(value)} {}

    T& operator*() const { return *value_; }

    // U 要和 T 相同，并且是普通类类型；返回地址只用于访问，不交出删除责任。
    // 编译器检查类模板时不因此报错；检查箭头成员模板时再代入 U，条件不满足就去掉这个成员。
    template<typename U = T>
    std::enable_if_t<std::is_same_v<U, T> && std::is_class_v<U>, U*> operator->() const
    { return value_.get(); }

private:
    std::unique_ptr<T> value_;
};

struct Record { int value = 9; };

int main()
{
    using Value = std::remove_reference_t<const int&>;

    // 先把 const int& 的引用去掉，得到 const int，再去掉 const 得到 int；直接给引用加减 const 不改变原对象的类型。
    using Plain = std::remove_const_t<Value>;
    using Common = std::common_type_t<int, double>;
    using Underlying = std::underlying_type_t<State>;

    static_assert(std::is_same_v<Plain, int> && std::is_same_v<Common, double>);

    // 把左值引用和另一种引用合并时，结果仍是左值引用；这里得到 int&。
    static_assert(std::is_same_v<std::add_lvalue_reference_t<int&&>, int&>);

    // 整数包装仍能创建；条件不满足只去掉 ->，不会阻止使用 *。
    LegacyPointer<int> scalar{std::make_unique<int>(2)};
    LegacyPointer<Record> object{std::make_unique<Record>()};

    assert(*scalar == 2 && object->value == 9);

    std::cout << "scalar=" << *scalar << " member=" << object->value
              << " enum=" << static_cast<Underlying>(State::ready) << '\n';
}
```

实际输出：

```text
scalar=2 member=9 enum=3
```

### 16.4.4 关联类型（Associated Types）

原书：书页 222—222，PDF 第 235—235 页。

容器通常能告诉你元素是什么类型、迭代器是什么类型；这些叫关联类型。
`<iterator>` 与 `<ranges>` 提供统一的查询别名。

| 别名 | 含义 |
|---|---|
| `std::ranges::range_value_t<R>` | 范围的元素值类型 |
| `std::iter_value_t<I>` | 迭代器的元素值类型 |
| `std::ranges::iterator_t<R>` | 由范围 begin 得到的迭代器类型 |

元素值的类型和 `*it` 的结果类型可能不同。
例如 `vector<bool>` 值类型是 bool，但访问可能返回代理。
泛型接口使用关联类型，比直接写某个容器的内部类型名称更合适。

下面以关联值类型约束整数范围，并验证迭代器关联类型。
条件只检查本例需要的类型和操作，不会检查相加会不会超出 int 范围。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/16_utilities/16_04_04_range_and_iterator_associated_types.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.4.4（Associated Types）；书页 222。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

// 遍历元素值类型为 int 的范围，函数返回后不保存它的引用。
// 从零开始相加，每一步结果都不能超出 int 范围；类型条件不会检查这一点。
template<std::ranges::input_range Range>
requires std::same_as<std::ranges::range_value_t<Range>, int>
int total(Range&& values)
{
    int result = 0;

    for (int value : values) result += value;
    return result;
}

int main()
{
    using Range = std::vector<int>;
    using Iterator = std::ranges::iterator_t<Range>;

    static_assert(std::same_as<std::ranges::range_value_t<Range>, int>);
    static_assert(std::same_as<std::iter_value_t<Iterator>, int>);

    // vector<bool> 的访问是代理，value type 仍然是 bool。
    static_assert(std::same_as<std::ranges::range_value_t<std::vector<bool>>, bool>);

    Range values{2, 3, 5};

    // 传入这个 vector 时直接使用原容器，遍历读取，不复制 vector。
    const int result = total(values);

    assert(result == 10);

    std::cout << "total=" << result << " first=" << *values.begin() << '\n';
}
```

实际输出：

```text
total=10 first=2
```

## 16.5 源位置（source_location）

原书：书页 222—223，PDF 第 235—236 页。

**原书日志函数（第 222 页）：**补回输出链中漏掉的 `<<`。

```cpp
import std;
using namespace std;
void log(const string& mess = "", const source_location loc = source_location::current())
{
    cout << loc.file_name() << '(' << loc.line() << ':' << loc.column() << ") "
         << loc.function_name() << ": " << mess;
}
void foo() { log("Hello"); }
```

原调用 foo 与 bar 都要记录调用处，不能把 current() 移入 log 函数体。
下方返回 source_location 的日志函数是便于检查的补充接口。

`source_location`（C++20）保存源代码位置。
`current()` 记录这次调用在源码中的位置。
成员包括 `file_name()`、`function_name()`、`line()` 与 `column()`。

文件名和函数名返回 C 风格字符串。
行号与列号为无符号整数，具体内容受实现影响。
调用时的源码路径、列号与函数名格式也可能变化。

把 `current()` 放在日志函数的默认参数中，可以记录调用点。
若在日志函数体里调用，则记录日志实现的位置。
下面打印调用处的位置，并保留一次构建的输出记录；增加或移动注释后，重新编译得到的行号也可能改变。

C++20 之前常用 `__FILE__`、`__LINE__` 宏传递位置。
如果只在封装函数内部展开宏，却不从调用处传入位置，记录的就只是封装函数内部那一行。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/16_utilities/16_05_source_location_reports_call_site.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.5（source_location）；书页 222。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

// 输出传入的消息并返回源码位置，不保存 message；调用期间消息字符必须还在。
// 不传位置参数就记录调用处；传了位置参数就使用给定的位置。
std::source_location log(std::string_view message,
                        std::source_location location = std::source_location::current())
{
    std::cout << location.file_name() << ':' << location.line() << ':' << location.column()
              << ' ' << location.function_name() << " | " << message << '\n';

    return location;
}

int main()
{
    // 这里没传位置参数，所以记录下面调用 log 的那一行；传入位置时就使用给定的位置。
    const auto location = log("hello");

    assert(location.line() != 0 && std::string_view{location.file_name()}.ends_with(".cpp"));

    // 文件路径、列号和函数名的具体写法由实现决定，不用断言检查固定拼写。
}
```

实际输出：

```text
a-tour-of-cpp-3rd-edition/examples/16_utilities/16_05_source_location_reports_call_site.cpp:17:27 int main() | hello
```

## 16.6 移动与转发（move() and forward()）

原书：书页 223—224，PDF 第 236—237 页。

**原书转交、交换与转发（第 223—224 页）：**唯一指针转交保留值 2。

```cpp
import std;
using namespace std;
void user()
{
    auto p = make_unique<int>(2);
    auto q = move(p); // p 为 nullptr
}
template<typename T>
void move_swap(T& a, T& b)
{
    T tmp{move(a)};
    a = move(b);
    b = move(tmp);
}
template<typename T, typename... Args>
unique_ptr<T> make_unique_example(Args&&... args)
{
    return unique_ptr<T>{new T{std::forward<Args>(args)...}};
}
```

为避免与标准模板产生名字冲突，这里给原 swap/make_unique 改本地示意名称。
花括号构造保留原意，但与标准 make_unique 的圆括号构造在 initializer_list 重载选择上可能不同。
原 push_back 示例复制 Hello、移动 World，并用 emplace_back 再复制 Hello。

```cpp
// 未定义行为：若移动后的 s2.size()<2，读取 s2[2] 超过允许的下标范围。
cout << s2[2];
```

源字符串不保证为空，也不保证仍有第三个字符。
只读 operator[] 在下标等于 size() 时可读到结尾空字符；大于 size() 则不满足前提。
这里保留原风险；下方先重新赋值再访问。

复制或移动常由值类别、重载和返回规则自动选择。
唯一指针不可复制，在变量之间转交所有权时需要显式移动。

`std::move` 只是转换值类别，本身不移动数据。
后续构造或赋值才可能选择移动操作，也可能实际复制。
例如，对 const 对象进行“移动”时，常因签名不匹配而改用复制。

通用交换可用一次移动构造和两次移动赋值。
下面通过 `exchange_values` 展示该意图。
使用时，类型要支持移动构造和赋值；还要考虑中途抛异常，以及两个参数指向同一个对象的情况。

`push_back(lvalue)` 通常复制新元素。
`push_back(std::move(value))` 可调用移动构造。
`emplace_back(lvalue)` 也可能复制，不能只看 emplace 名称。

移动是否降低成本需要测量，不能一概认为它更快。
移动后源对象还在，但它原来的资源可能已经被取走；后续代码不能假定内容没变。
原例直接访问移动后字符串下标，可能不满足范围前提。

标准库多数类型的移动后状态为有效但未指定。
可以销毁或重新赋值；要做其他操作，先确认这个类型在移动后仍满足该操作的要求。
`unique_ptr` 转移后源为空有明确规定。

原文称移动后 `vector`、`string` 一定为空，不是通用保证。
下面先给源字符串赋新值，再读取它。
用户类型也应明确其移动后能做什么。

返回局部对象时，通常直接写 `return value`。
写 `return std::move(value)` 可能阻止命名返回值优化。
不要在每个返回表达式上都额外添加转换。

`std::forward<T>` 用于保持转发引用参数的原值类别。
传入左值时，推导和引用折叠可能让 `T&&` 成为左值引用；forward 会按推导出的 T 恢复原值类别。
标准 `make_unique` 会逐个转发参数来构造目标。

参数包转发写作 `std::forward<Args>(args)...`。
转发到可能消费参数的函数后，不应再次消费同一对象。
转发不一定真的移动；目标函数如果取走了资源，后面的代码就要按资源已经被取走来处理。

完整模块补充：C++23；不含模块导入：C++14。[独立示例](../examples/16_utilities/16_06_ownership_move_and_perfect_forwarding.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.6（move() and forward()）；书页 223。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
#include <cassert>

import std;

// 交换两个对象；T 要能从 T&& 创建对象，也要能从 T&& 赋值。
// 如果两个参数指向同一个对象，T 的移动赋值还要能处理自己赋值给自己。
// 操作抛异常后的对象状态由 T 决定，本函数不会恢复已经完成的修改。
template<typename T>
void exchange_values(T& first, T& second)
{
    // 先移动构造临时值，再进行两次移动赋值。
    T temporary{std::move(first)};
    first = std::move(second);
    second = std::move(temporary);
}

const char* category(const std::string&) { return "lvalue"; }

const char* category(std::string&&) { return "rvalue"; }

// 按原来的左值或右值类别调用 category，返回对应的固定字符串，不保存参数。
// 传入的参数必须能这样调用 category。
template<typename T>
const char* relay(T&& value)
{
    // value 作为参数名是左值；forward<T> 把它恢复为调用前的值类别。
    return category(std::forward<T>(value));
}

int main()
{
    auto owner = std::make_unique<int>(2);
    auto receiver = std::move(owner);

    assert(!owner && *receiver == 2); // unique_ptr 对源为空有明确保证。

    std::string first = "Hello";
    std::string second = "World";
    std::vector<std::string> values;

    // first 是已有字符串，这次插入会复制它；emplace_back(first) 也会从它复制一个字符串。
    values.push_back(first);
    values.push_back(std::move(second));
    second = "reused"; // 先赋新值，再使用；不假定移动后的字符串为空。
    values.emplace_back(first);

    assert(first == "Hello" && values[1] == "World");

    exchange_values(first, second);

    std::cout << "owner=" << *receiver << " swapped=" << first << ',' << second << '\n';
    std::cout << "forward=" << relay(first) << ',' << relay(std::string{"temporary"}) << '\n';
}
```

实际输出：

```text
owner=2 swapped=reused,Hello
forward=lvalue,rvalue
```

## 16.7 位操作（Bit Manipulation）

原书：书页 224—225，PDF 第 237—238 页。

**原书表示转换（第 224 页）：**先复制 double 的表示，再复制指针表示。

```cpp
import std;
using namespace std;
void user()
{
    double val = 7.2;
    auto x = bit_cast<uint64_t>(val); // 要求两类型同大小且 uint64_t 存在
    auto y = bit_cast<uint64_t>(&val); // 还要求指针与 uint64_t 同大小
}
```

以上只是表示观察，不把整数恢复为任意可解引用指针。
原书另一片段包含未创建 Word 对象的字节缓冲区访问，不能照此运行。

```cpp
// 未定义行为：字节位置没有有效的 Word 对象，转换指针不建立其生命周期。
struct Word { std::byte b[8]; };
std::byte buffer[1024];
auto p = bit_cast<Word*>(&buffer[i]);
auto value = bit_cast<int64_t>(*p);
```

原页最后一行又声明 auto i，与前面的下标名字冲突；此处用 value 区分。
修正应把初始化的八个字节复制到 Word 值，再按值转换，不经 Word* 解引用。
下方 uint32_t/byte 往返是同一表示复制机制的补充。

`<bit>`（C++20）提供表示复制、位计数与旋转等操作。
低层代码可以查看内存中的字节，但通过某种类型访问时，那里必须有允许这样访问的有效对象。

`bit_cast<To>(value)` 把 value 的内存字节复制到一个 To 值中。
两种类型要同样大，并且都能安全地按字节复制，也就是可平凡复制。
复制出的字节还要是目标类型允许的值，不能凭同样大就随意转换。

原文把 double 表示复制到 64 位整数。
这要求 `sizeof(double) == sizeof(uint64_t)`，不能默认该条件总是成立。
浮点格式与端序会影响具体位图，不能编造统一输出。

原文还有指针位转换与字节缓冲区强转对象的示例。
把字节地址变成对象指针，不会自动在那儿创建对象，也不会修好对齐或通过错误类型访问的问题。
涉及指针的 `bit_cast` 还不能用于常量表达式。

本例改为按值复制到字节数组，再复制回原整数。
不从字节缓冲区解引用不存在的 `Word` 对象。
往返断言不依赖实际字节序。

`std::byte`（C++17）表示尚无字符或数值含义的字节。
它支持位逻辑与移位，不支持整数那样的普通算术。
原文强调 `std::` 以避免其他同名类型；也可明确引入该名称。

| 操作 | 含义 |
|---|---|
| `bit_width(unsigned_value)` | 表示该值需要的最少二进制位数，零为 0 |
| `popcount(unsigned_value)` | 1 位的数量 |
| `rotl(value,n)`、`rotr(value,n)` | 按值的位宽循环左转或右转 |
| `to_integer<Int>(byte)` | 显式取得 byte 的整数值 |

旋转不修改传入变量。
这些计数与旋转接口主要使用无符号整数，避免符号位规则混淆。
需要更大的固定长度位集合时，可使用 §15.3.2 的 `bitset`。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/16_utilities/16_07_bit_cast_bytes_unsigned_width_and_rotation.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.7（Bit Manipulation）；书页 224。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

int main()
{
    const std::uint32_t value = 0x01020304U;

    // 把整数的字节复制到数组，不通过指针读取尚未创建的对象。
    const auto bytes = std::bit_cast<std::array<std::byte, sizeof(value)>>(value);
    const auto recovered = std::bit_cast<std::uint32_t>(bytes);

    assert(recovered == value); // 不假定字节序。

    const std::byte flags{0b0011};

    // 按位或产生新 byte 值，flags 自身保持原来的位模式。
    const auto combined = flags | std::byte{0b0100};
    const unsigned bits = 0b1011U;

    assert(std::popcount(bits) == 3 && std::bit_width(bits) == 4);

    // 旋转按 uint32_t 的 32 位宽度把移出位移回另一端，不像普通移位那样丢弃高位。
    const auto rotated = std::rotl(std::uint32_t{1}, 8);

    assert(rotated == 256 && std::rotr(rotated, 8) == 1);

    std::cout << "byte=" << std::to_integer<unsigned>(combined)
              << " width=" << std::bit_width(bits) << " ones=" << std::popcount(bits)
              << " rotated=" << rotated << " roundtrip=" << (recovered == value) << '\n';
}
```

实际输出：

```text
byte=7 width=4 ones=3 rotated=256 roundtrip=1
```

## 16.8 退出程序（Exiting a Program）

原书：书页 225—225，PDF 第 238—238 页。

错误处理方式取决于谁能处理该错误，以及程序能否合理恢复。
不是所有错误都该终止整个程序。

| 情况 | 原书建议 |
|---|---|
| 常见问题，直接调用者能处理 | 返回错误码或类似结果 |
| 不常见问题，需外层处理 | 抛异常 |
| 严重到正常代码无法恢复 | 结束程序 |

下面列出原文四个退出入口。
退出处理函数应尽量少依赖可能已损坏的程序状态。

| 接口 | 行为与清理 |
|---|---|
| `exit(status)` | 执行退出处理并析构静态对象；不析构当前调用栈上的局部对象 |
| `abort()` | 异常终止，通常不执行正常清理；系统可能生成诊断 |
| `quick_exit(status)` | 执行 `at_quick_exit` 注册的函数，不执行普通析构 |
| `terminate()` | 调用 terminate handler，默认通常调用 `abort()` |

`atexit` 与 `at_quick_exit` 分别注册两类处理函数。
从 `main` 返回时，先析构其自动对象，再进入正常退出处理。
直接调用 `exit` 不会逐层退出当前函数，也不会析构这些函数里的局部对象。

原文笼统称四种函数“不调用析构”，需要细分。
`exit` 会析构静态存储对象，但不会析构活动自动对象。
处理函数调用顺序及静态析构还遵守各自的标准规则。

处理函数可以尝试输出最小诊断信息，或由外部系统将程序重启到已知状态。
日志也未必安全：I/O 可能正是已损坏的状态之一。
因此不要依靠复杂的恢复逻辑证明终止路径可靠。

通用库遇到问题时，不应擅自结束调用它的整个程序。
应把恢复或终止策略交给调用者与应用层。

示例默认从 main 返回，另提供 `exit`、`quick_exit`、`terminate` 模式。
自定义终止处理器用 `_Exit(3)` 结束。

退出码 3 由本例自行规定。
`abort` 模式只编译，不运行；它会异常结束独立进程。

完整模块补充：C++23；不含模块导入：C++11。[独立示例](../examples/16_utilities/16_08_return_exception_and_exit_cleanup.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.8（Exiting a Program）；书页 225。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
#include <cassert>
#include <cstdlib>

import std;

// 析构时打印一行，用来观察局部对象何时被清理；是否析构仍由退出方式决定。
struct Cleanup {
    ~Cleanup() { std::cout << "automatic cleanup\n"; }
};

// 注册给 atexit，在正常退出时调用；它不负责析构当前函数的局部对象。
void registered_cleanup() { std::cout << "atexit cleanup\n"; }

// 注册给 at_quick_exit，在快速退出时调用；输出后立即刷新流。
void quick_cleanup() { std::cout << "quick cleanup\n" << std::flush; }

// 有效时返回 0，否则返回错误码 1，由调用者决定是否继续。
int recoverable(bool valid) { return valid ? 0 : 1; }

// valid 为 false 时抛 runtime_error，true 时正常返回。
void exceptional(bool valid)
{
    if (!valid) throw std::runtime_error{"invalid"};
}

int main(int argc, char* argv[])
{
    Cleanup cleanup;

    // 注册的退出函数和局部对象析构分别处理；直接调用 exit 仍会执行这个回调。
    const int registration = std::atexit(registered_cleanup);
    if (registration != 0) return 2;
    if (argc > 1 && std::string{argv[1]} == "exit") {
        std::cout << "calling exit\n" << std::flush;
        std::exit(EXIT_SUCCESS); // 不析构当前函数的局部对象。
    }

    if (argc > 1 && std::string{argv[1]} == "quick_exit") {
        // quick_exit 只调用它自己的注册函数，不调用上面的 atexit 回调，也不析构这里的 Cleanup。
        const int quick_registration = std::at_quick_exit(quick_cleanup);
        if (quick_registration != 0) return 2;
        std::cout << "calling quick_exit\n" << std::flush;
        std::quick_exit(EXIT_SUCCESS); // 只调用 at_quick_exit 注册的函数。
    }

    if (argc > 1 && std::string{argv[1]} == "terminate") {
        std::set_terminate([] {
            std::cout << "terminate handler\n" << std::flush;
            std::_Exit(3); // 演示处理函数，不触发默认 abort。
        });
        std::terminate();
    }

    if (argc > 1 && std::string{argv[1]} == "abort") std::abort();

    // 默认路径让调用者处理返回码，再捕获异常，因此可继续到正常返回。
    assert(recoverable(false) == 1);

    try {
        exceptional(false);
        return 1;
    } catch (const std::runtime_error&) {
        std::cout << "exception caught\n";
    }

    std::cout << "returning normally\n";

    return EXIT_SUCCESS; // 从 main 返回，先析构局部对象，再执行正常退出处理。
}
```

实际输出：

```text
exception caught
returning normally
automatic cleanup
atexit cleanup
```

同一程序的 `exit` 模式，实际退出码 0：

```bash
cmake -B build
cmake --build build --target 16_08_return_exception_and_exit_cleanup
ctest --test-dir build --output-on-failure -R "^(16_08_return_exception_and_exit_cleanup)$"

build/modules/bin/16_08_return_exception_and_exit_cleanup exit
```

```text
calling exit
atexit cleanup
```

同一程序的 `quick_exit` 模式，实际退出码 0：

```bash
cmake -B build
cmake --build build --target 16_08_return_exception_and_exit_cleanup
ctest --test-dir build --output-on-failure -R "^(16_08_return_exception_and_exit_cleanup)$"

build/modules/bin/16_08_return_exception_and_exit_cleanup quick_exit
```

```text
calling quick_exit
quick cleanup
```

同一程序的 `terminate` 模式，实际退出码 3：

```bash
cmake -B build
cmake --build build --target 16_08_return_exception_and_exit_cleanup
ctest --test-dir build --output-on-failure -R "^(16_08_return_exception_and_exit_cleanup)$"

build/modules/bin/16_08_return_exception_and_exit_cleanup terminate
```

```text
terminate handler
```

## 16.9 建议（Advice）

原书：书页 225—226，PDF 第 238—239 页。

以下保留原文顺序与全部 22 条建议。
第 16 条沿用原书的保守建议，具体类型规则见 §16.6。

| 序号 | 原书建议 |
|---|---|
| 1 | 有用的库不必规模大或结构复杂。 |
| 2 | 在声称代码高效之前，先测量程序。 |
| 3 | 用 `duration_cast` 以合适的单位报告测量结果。 |
| 4 | 在源码中表达日期时，用 `November/28/2021` 等符号形式。 |
| 5 | 计算所得日期用 `ok()` 检查有效性。 |
| 6 | 处理不同地点的时间时，使用 `zoned_time`。 |
| 7 | 用 lambda 把参数和成员调用改成当前算法需要的写法。 |
| 8 | 用 `mem_fn` 或 lambda 把成员调用适配为普通调用。 |
| 9 | 需要保存可调用对象时，使用 `function`。 |
| 10 | 优先用 concepts 写清模板要求，少在接口里堆很多类型检查。 |
| 11 | 可以在代码里写出对类型的要求，例如必须能复制或能调用。 |
| 12 | 能写出相同要求时，优先用 concepts，再考虑 traits 和 `enable_if`。 |
| 13 | 用 `source_location` 给调试和日志加入源位置。 |
| 14 | 避免不必要的显式 `std::move()`。 |
| 15 | 只把 `std::forward()` 用于转发。 |
| 16 | 原书要求移动或转发后不再读取源；实际允许操作见 §16.6。 |
| 17 | 处理暂时不当作字符或数字解释的字节时，用 `std::byte`。 |
| 18 | 用无符号整数或位集合执行位操作。 |
| 19 | 直接调用者能处理问题时，返回错误码。 |
| 20 | 问题需要交给更外层处理时，抛异常。 |
| 21 | 无法合理恢复时，应用层可调用退出或终止接口。 |
| 22 | 通用库不应无条件终止程序。 |

下面显式转换时间单位，并把负输入交回调用者处理。
这个函数返回整数毫秒，不足一毫秒的部分会丢掉，不能当作完整保留了输入。

完整模块补充：C++23；不含模块导入：C++20。[独立示例](../examples/16_utilities/16_09_explicit_time_units_and_recoverable_failure.cpp)

```cpp
// 对应《A Tour of C++》第 3 版 §16.9（Advice）；书页 225。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
#include <cassert>

import std;

// 输入按微秒计算；负数返回 nullopt，非负数换成整数毫秒，不足一毫秒的部分丢掉。
// 返回值自己保存时长；调用者要先检查有没有值。
std::optional<std::chrono::milliseconds> delay(int microseconds)
{
    if (microseconds < 0) return std::nullopt;

    // 先排除负数，再换算刻度；不足一毫秒的部分不进入结果。
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::microseconds{microseconds});
}

int main()
{
    const auto valid = delay(2300);
    const auto invalid = delay(-1);

    // 短路求值先确认 valid 有值，再通过箭头读取内部时长。
    assert(valid && valid->count() == 2 && !invalid);

    std::cout << "delay=" << *valid << " invalid=" << !invalid << '\n';
}
```

实际输出：

```text
delay=2ms invalid=1
```
