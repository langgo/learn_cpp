/*
文件：examples/04_error_handling/04_04_expected_results_and_exception_propagation_cpp23.cpp
示例：expected 输入解析与上层异常边界
作用：把 42 和 many 解析成整数或 ParseError；必须拿到整数的上层任务在失败时改为抛出异常。
知识点：
  - C++23 expected 保存成功值或错误，读取前要先检查当前是哪一种。
  - from_chars 用错误码报告解析失败，结束指针说明读到了哪里。
  - 解析函数返回错误，上层函数无法继续时抛出异常，main 再处理这个异常。
背景与标准：
  对应《A Tour of C++》第三版 §4.4；书内第 47 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23。
*/

#include <cassert>

import std;

enum class ParseError { invalid, out_of_range };

// 解析完整的十进制 int，负数也可接受；用 expected 返回成功值、格式错误或超范围错误。
std::expected<int, ParseError> parse_count(std::string_view input) {
    int result = 0;
    const auto parsed = std::from_chars(input.data(), input.data() + input.size(), result);
    if (parsed.ec == std::errc::result_out_of_range) 
        return std::unexpected(ParseError::out_of_range);

    // 即使已有数字前缀也要求消耗全部字符，避免把尾随文本静默当成成功。
    if (parsed.ec != std::errc{} || parsed.ptr != input.data() + input.size()) {
        return std::unexpected(ParseError::invalid);
    }

    return result;
}

// 这个函数必须拿到整数，解析失败就抛出 runtime_error，由调用者处理。
int load_required_count(std::string_view input) {
    const auto result = parse_count(input);
    if (!result) 
        throw std::runtime_error{"required count unavailable"};

    // 只有保存成功值时才能用 *result，上面的检查已排除失败情况。
    return *result;
}

// 这里不处理解析失败，load_required_count 抛出的异常继续交给调用者。
int plan_work(std::string_view input) { 
    return load_required_count(input); 
}

int main() {
    const auto good = parse_count("42");
    const auto bad = parse_count("many");

    assert(good && *good == 42 && !bad);

    std::cout << "value=" << *good << " invalid=" << std::boolalpha
              << (bad.error() == ParseError::invalid) << '\n';

    try { std::cout << plan_work("many") << '\n'; }
    catch (const std::runtime_error& error) { 
        std::cout << "task " << error.what() << '\n'; 
    }
}
