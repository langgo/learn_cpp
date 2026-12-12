// 最低标准：C++17；filesystem 仅用于隔离临时文件。
// 对应《A Tour of C++》§10.4，原书第 112—113 页。
// 执行原书文件流算法；隔离目录使用 C++17 filesystem 补充，非原书 API。
#include <algorithm>
#include <cassert>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <set>
#include <stdexcept>
#include <string>
#include <system_error>
#include <type_traits>

// 用 RAII 限定本次文件的目录生命周期；这是文件管理补充，不改变原书的流算法。
class TemporaryDirectory {
public:
    TemporaryDirectory()
    {
        const auto parent = std::filesystem::temp_directory_path();
        for (int index = 0; index < 100; ++index) {
            auto candidate = parent / ("cpp-tour-10-04-" + std::to_string(index));
            std::error_code error;
            // 只接管成功新建的目录；已存在的目录不属于本对象，换一个名字重试。
            if (std::filesystem::create_directory(candidate, error)) {
                // swap 不抛异常，创建成功后立即接管清理责任。
                path_.swap(candidate);
                return;
            }
            if (error)
                throw std::filesystem::filesystem_error{"create directory", candidate, error};
        }
        throw std::runtime_error{"no temporary directory available"};
    }
    // 清理尽力执行；error_code 重载仍可能因分配等原因抛异常。
    ~TemporaryDirectory() noexcept
    {
        try {
            std::error_code ignored;
            std::filesystem::remove_all(path_, ignored);
        } catch (...) {
            // 析构不传播清理异常；失败时目录可能残留。
        }
    }
    // 目录只由本对象清理；本例不提供复制或转移所有权。
    TemporaryDirectory(const TemporaryDirectory&) = delete;
    TemporaryDirectory& operator=(const TemporaryDirectory&) = delete;
    TemporaryDirectory(TemporaryDirectory&&) = delete;
    TemporaryDirectory& operator=(TemporaryDirectory&&) = delete;
    const std::filesystem::path& path() const { return path_; }
private:
    std::filesystem::path path_;
};

int main()
try {
    // 先建立目录拥有者，后建立文件流；逆序析构使文件流先关闭，再删除目录。
    static_assert(!std::is_copy_constructible_v<TemporaryDirectory>);
    static_assert(!std::is_move_constructible_v<TemporaryDirectory>);
    static_assert(std::is_nothrow_destructible_v<TemporaryDirectory>);
    TemporaryDirectory temporary;
    const auto source = temporary.path() / "10_04_input.txt";
    const auto target = temporary.path() / "10_04_output.txt";
    {
        std::ofstream file{source};
        if (!file)
            throw std::runtime_error{"cannot open input fixture"};
        file << "pear apple pear banana apple";
        // 显式关闭后检查最终状态，以发现缓冲数据提交时才出现的写入失败。
        file.close();
        if (!file)
            throw std::runtime_error{"cannot write input fixture"};
    }
    std::ifstream input{source};
    std::ofstream output{target};
    // 构造流不保证打开成功；在交给流迭代器之前检查，避免空输入掩盖打开失败。
    if (!input || !output)
        throw std::runtime_error{"cannot open files"};
    // 输入迭代器按空白提取字符串，set 保持有序唯一键；不会保留原文件的空格布局。
    const std::set<std::string> words{
        std::istream_iterator<std::string>{input},
        std::istream_iterator<std::string>{}
    };
    // 有序集合已排除重复；copy 只输出已有词，每个词后附加换行。
    std::copy(words.begin(), words.end(),
              std::ostream_iterator<std::string>{output, "\n"});
    // 正常耗尽应到 EOF；badbit 表示底层读取错误，即使同时到 EOF 也不能当作成功。
    if (!input.eof() || input.bad())
        throw std::runtime_error{"input failure"};
    output.close(); // 关闭后检查，包含缓冲写入状态。
    if (!output)
        throw std::runtime_error{"output failure"};
    std::ifstream check{target};
    if (!check)
        throw std::runtime_error{"cannot reopen output"};
    // 字符缓冲迭代器保留换行，不进行空白跳过；完整读回验证实际落盘文本。
    const std::string result{std::istreambuf_iterator<char>{check},
                              std::istreambuf_iterator<char>{}};
    assert(result == "apple\nbanana\npear\n");
    std::cout << "file result:\n" << result;
    std::cout << "readback verified: true\n";
}
catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
