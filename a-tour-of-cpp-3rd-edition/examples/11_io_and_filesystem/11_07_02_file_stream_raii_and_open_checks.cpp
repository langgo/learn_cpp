// 对应《A Tour of C++》第三版 §11.7.2；原书第 147—147 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。

#include <cassert>
import std;

class TaskDirectory {
    std::filesystem::path path_;
    bool owned_ = false;
public:
    explicit TaskDirectory(const std::string& task)
    {
        // 先构造路径，再创建目录；成功后仅设置所有权标志，这一步不抛出异常。
        const auto root = std::filesystem::temp_directory_path();
        for (int attempt = 0; attempt != 1000; ++attempt) {
            path_ = root / (task + "_" + std::to_string(attempt));
            std::error_code error;
            if (std::filesystem::create_directory(path_, error)) {
                owned_ = true;
                return;
            }
            if (error) throw std::filesystem::filesystem_error("create task directory", path_, error);
        }
        throw std::runtime_error("no task directory available");
    }
    TaskDirectory(const TaskDirectory&) = delete;
    TaskDirectory& operator=(const TaskDirectory&) = delete;
    TaskDirectory(TaskDirectory&&) = delete;
    TaskDirectory& operator=(TaskDirectory&&) = delete;
    ~TaskDirectory() noexcept
    {
        // 析构时只清理由本对象成功创建的目录，并在内部处理清理异常。
        if (owned_) {
            try { std::error_code error; std::filesystem::remove_all(path_, error); }
            catch (...) {}
        }
    }
    const std::filesystem::path& path() const noexcept { return path_; }
};

int main()
{
    const TaskDirectory directory{"tour3_11_07_02"};
    const auto file = directory.path() / "record.bin";
    {
        // 二进制模式不转换平台文本换行，仍按指定的字符序列写入。
        std::ofstream output{file, std::ios::binary};
        if (!output) return 1;
        output << "Hello, file!\n";
        output.close();
        if (!output) return 2;
    }
    std::ifstream input{file, std::ios::binary};
    if (!input) return 3;
    std::string line;
    if (!std::getline(input, line)) return 4;
    assert(line == "Hello, file!");
    input.close();
    std::fstream both{file, std::ios::in | std::ios::out | std::ios::binary};
    if (!both) return 5;
    both.seekp(0);
    both << 'h';
    both.flush();
    both.seekg(0);
    char first = '\0';
    if (!both.get(first)) return 6;
    assert(first == 'h');
    both.close();
    if (!both) return 7;
    std::cout << "read: " << line << '\n' << "read/write first: " << first << '\n';
    std::ifstream missing{directory.path() / "missing"};
    assert(!missing);
    std::cout << "missing file detected: true\n";
}
