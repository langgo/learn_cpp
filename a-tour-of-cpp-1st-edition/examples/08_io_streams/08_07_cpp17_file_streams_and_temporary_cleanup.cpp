// 对应《A Tour of C++》§8.7；原书第 92 页。
// 教学重点：文件流：打开、读写、关闭与文件生命周期；临时目录隔离为 C++17 补充。

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <system_error>
#include <type_traits>

// 本例为原书文件流主题补充 C++17 写法：RAII 对象清理本次创建的目录，文件流管理各自的文件句柄。
// 路径值可以复制；拥有者禁止复制，避免重复清理。
class TemporaryDirectory {
public:
    TemporaryDirectory()
    {
        // 随机后缀只用于路径隔离，不打印或断言固定随机序列。
        std::random_device random;
        for (int attempt = 0; attempt < 100; ++attempt) {
            auto candidate = std::filesystem::temp_directory_path() /
                ("cpp_tour_08_07_" + std::to_string(random()) + "_" +
                 std::to_string(attempt));
            // 直接尝试创建目录，以返回值判断本次是否创建成功，避免先检查存在再创建的竞争窗口。
            if (std::filesystem::create_directory(candidate)) {
                // swap 不抛异常，创建成功后立即接管清理责任。
                path_.swap(candidate);
                return;
            }
        }
        // 有限次数仍无法取得目录时报告失败；不把别的示例目录当作自己的可清理资源。
        throw std::runtime_error{"cannot create unique temporary directory"};
    }
    // 析构时尽力清理；error_code 重载仍可能因分配等原因抛出异常。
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
    // 返回的只读引用借用成员路径；调用方不得在对象销毁后继续通过该引用访问路径。
    const std::filesystem::path& path() const { return path_; }
private:
    std::filesystem::path path_;
};

int main()
{
    // C++17 补充：唯一目录隔离本节文件，离开作用域自动清理。
    static_assert(!std::is_copy_constructible_v<TemporaryDirectory>);
    static_assert(!std::is_move_constructible_v<TemporaryDirectory>);
    static_assert(std::is_nothrow_destructible_v<TemporaryDirectory>);
    TemporaryDirectory temporary;
    const auto file = temporary.path() / "entry_08_07.txt";
    {
        // 给出路径才真正打开文件；is_open 检查关联，流条件检查错误状态，两者含义不同。
        std::ofstream output{file};
        if (!output.is_open() || !output) return 1;
        output << "John 123456\n";
        // 显式关闭会提交缓冲输出；再检查状态，才能发现写入或关闭阶段的错误。
        output.close();
        if (!output) return 1;
    }
    {
        // 上一作用域已经关闭输出文件，现在用同样的格式化提取接口从文件读回值。
        std::ifstream input{file};
        if (!input.is_open() || !input) return 1;
        std::string name;
        int number = 0;
        if (!(input >> name >> number)) return 1;
        assert(name == "John" && number == 123456);
        std::cout << name << ' ' << number << '\n';
    }
    {
        // 明确指定输入与输出模式；读写流也能用 getline，作用域结束时自动关闭文件句柄。
        std::fstream both{file, std::ios::in | std::ios::out};
        if (!both.is_open() || !both) return 1;
        std::string line;
        if (!std::getline(both, line)) return 1;
        assert(line == "John 123456");
        std::cout << "fstream read: " << line << '\n';
    }
    // 默认构造尚未关联文件，即使状态尚好也不能据此判断已打开；原书这里缺少打开动作。
    std::ifstream unopened;
    assert(!unopened.is_open());
    std::cout << "default constructed stream attached: false\n";
    // 所有文件流已离开作用域后再删除文件；文件删除结果显式检查，目录随后由 temporary 析构清理。
    if (!std::filesystem::remove(file)) return 1;
    assert(!std::filesystem::exists(file));
    std::cout << "temporary file removed: true\n";
}
