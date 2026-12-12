// 对应《A Tour of C++》第三版 §4.4；书内第 47 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23。。
#include <cassert>
import std;

enum class ParseError { invalid, out_of_range };
std::expected<int, ParseError> parse_count(std::string_view input) {
    int result = 0;
    const auto parsed = std::from_chars(input.data(), input.data() + input.size(), result);
    if (parsed.ec == std::errc::result_out_of_range) return std::unexpected(ParseError::out_of_range);
    if (parsed.ec != std::errc{} || parsed.ptr != input.data() + input.size()) {
        return std::unexpected(ParseError::invalid); // 将可预期的输入失败交给直接调用者处理。
    }
    return result;
}

int load_required_count(std::string_view input) {
    const auto result = parse_count(input);
    if (!result) throw std::runtime_error{"required count unavailable"};
    return *result; // 上层任务无法完成时，由前面的检查抛出异常，交给更上层处理。
}
int plan_work(std::string_view input) { return load_required_count(input); }

int main() {
    const auto good = parse_count("42");
    const auto bad = parse_count("many");
    assert(good && *good == 42 && !bad);
    std::cout << "value=" << *good << " invalid=" << std::boolalpha
              << (bad.error() == ParseError::invalid) << '\n';
    try { std::cout << plan_work("many") << '\n'; }
    catch (const std::runtime_error& error) { std::cout << "task " << error.what() << '\n'; }
}
