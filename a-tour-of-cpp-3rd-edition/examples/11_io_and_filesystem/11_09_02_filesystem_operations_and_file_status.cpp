// 对应《A Tour of C++》第三版 §11.9.2；原书第 153—154 页。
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
    namespace fs = std::filesystem;
    const TaskDirectory directory{"tour3_11_09_02"};
    const auto source = directory.path() / "lesson.cpp";
    {
        std::ofstream output{source};
        if (!output) return 1;
        output << "int main() {}\n";
        output.close();
        if (!output) return 2;
    }
    const auto nested = directory.path() / "nested" / "child";
    const bool made = fs::create_directories(nested);
    assert(made && fs::is_directory(nested));
    const auto copy = directory.path() / "copy.cxx";
    const bool copied = fs::copy_file(source, copy);
    assert(copied && fs::file_size(copy) == fs::file_size(source));
    std::error_code error;
    fs::copy(source, directory.path() / "another.C", error);
    if (error) return 3;
    // 查询只返回某一时刻的状态，无法阻止其他进程修改文件。
    const auto status = fs::status(source);
    assert(fs::is_regular_file(status) && fs::status_known(status));
    std::cout << "regular source: " << std::boolalpha << fs::is_regular_file(status) << '\n';
    std::vector<fs::path> paths;
    for (const fs::directory_entry& entry : fs::directory_iterator{directory.path()})
        paths.push_back(entry.path().filename());
    std::sort(paths.begin(), paths.end());
    for (const auto& path : paths) {
        std::cout << "entry: " << path.generic_string();
        const auto extension = path.extension().string();
        if (extension == ".cpp" || extension == ".C" || extension == ".cxx")
            std::cout << " [C++ name]";
        std::cout << '\n';
    }
    int recursive_count = 0;
    for (const auto& entry : fs::recursive_directory_iterator{directory.path()}) {
        (void)entry;
        ++recursive_count;
    }
    assert(recursive_count == 5);
    std::cout << "recursive entries: " << recursive_count << '\n';
    const bool removed = fs::remove(copy);
    assert(removed && !fs::exists(copy));
    const bool absent = fs::exists(directory.path() / "missing", error);
    assert(!absent && !error);
    std::cout << "absent path: false; error: false\n";
    const auto invalid_size = fs::file_size(directory.path() / "missing", error);
    (void)invalid_size;
    assert(error);
    std::cout << "missing file_size error: true\n";
    try { (void)fs::file_size(directory.path() / "missing"); }
    catch (const fs::filesystem_error&) { std::cout << "throwing overload: filesystem_error\n"; }
}
