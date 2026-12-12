// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.3.1，原书第 179—181 页。
#include <cassert>
import std;

class TaskDirectory {
public:
    TaskDirectory()
    {
        const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
        path_ = std::filesystem::temp_directory_path() / ("tour_cpp_13_3_1_" + std::to_string(stamp));
        if (!std::filesystem::create_directory(path_)) throw std::runtime_error{"task directory exists"};
    }
    TaskDirectory(const TaskDirectory&) = delete;
    TaskDirectory& operator=(const TaskDirectory&) = delete;
    ~TaskDirectory() noexcept
    {
        // error_code 只接收文件系统错误；分配异常也不能传播出析构函数。
        try {
            std::error_code error;
            std::filesystem::remove_all(path_, error);
        } catch (...) {
            // 仅尽力清理自己的目录，失败不覆盖正在传播的异常。
        }
    }
    const std::filesystem::path& path() const { return path_; }
private:
    std::filesystem::path path_;
};

int main()
try {
    TaskDirectory task;
    const auto source = task.path() / "input.txt";
    const auto target = task.path() / "output.txt";
    { std::ofstream fixture{source}; fixture << "pear apple pear banana"; fixture.close();
      if (!fixture) throw std::runtime_error{"fixture write failed"}; }
    std::ifstream input{source};
    if (!input) throw std::runtime_error{"input open failed"};
    std::vector<std::string> words{std::istream_iterator<std::string>{input},
                                  std::istream_iterator<std::string>{}};
    if (!input.eof() || input.bad()) throw std::runtime_error{"input failed"};
    std::ranges::sort(words);
    std::ofstream output{target};
    if (!output) throw std::runtime_error{"output open failed"};
    std::ranges::unique_copy(words, std::ostream_iterator<std::string>{output, "\n"});
    output.close();
    if (!output) throw std::runtime_error{"output failed"};
    std::ifstream result{target};
    const std::string content{std::istreambuf_iterator<char>{result}, std::istreambuf_iterator<char>{}};
    assert(content == "apple\nbanana\npear\n");
    std::cout << content;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
