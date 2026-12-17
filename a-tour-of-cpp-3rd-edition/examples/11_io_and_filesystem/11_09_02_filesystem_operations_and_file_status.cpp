/*
文件：examples/11_io_and_filesystem/11_09_02_filesystem_operations_and_file_status.cpp
示例：创建、复制、查询并删除文件
作用：在临时目录中创建目录和文件副本，遍历并排序显示，再对照不存在路径的错误码和异常。
知识点：
  - create_directories 返回是否创建了新目录，remove 返回是否实际删除了对象。
  - 目录遍历顺序不固定，先保存路径再排序，可以固定展示顺序。
  - file_status 只记录查询当时的情况，其他进程之后仍可能改变文件。
  - 带 error_code 的调用用错误码报告操作失败；另一种调用可以抛出 filesystem_error。
背景与标准：
  对应《A Tour of C++》第三版 §11.9.2；原书第 153—154 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

// 负责清理自己创建的临时目录；不能复制或移动，避免多个对象负责删除同一目录。
class TaskDirectory {
    std::filesystem::path path_;
    // 只有创建目录成功后才设为 true；销毁时只有 true 才尝试清理这个目录。
    bool owned_ = false;

public:
    // 构造成功就已经创建了目录；系统出错或所有候选名字都用完时抛出异常。
    explicit TaskDirectory(const std::string& task)
    {
        // 先准备好路径再创建目录；创建成功后只改 bool 标记，这一步不会抛出异常。
        const auto root = std::filesystem::temp_directory_path();
        for (int attempt = 0; attempt != 1000; ++attempt) {
            path_ = root / (task + "_" + std::to_string(attempt));
            std::error_code error;

            // 只有新建成功才负责清理；目录已存在且没有其他错误时，换下一个名字继续试。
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

    // 尝试删除自己创建的目录；清理出错也不抛出异常，目录可能仍留在磁盘上。
    ~TaskDirectory() noexcept
    {
        if (owned_) {
            try { std::error_code error; std::filesystem::remove_all(path_, error); }
            catch (...) {}
        }
    }

    // 返回 path_ 的引用，不复制路径；使用这个引用时，TaskDirectory 对象必须还在。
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

    // true 表示新建了目录；如果这些目录本来都已存在，可以返回 false 而不报错。
    const bool made = fs::create_directories(nested);

    assert(made && fs::is_directory(nested));

    const auto copy = directory.path() / "copy.cxx";

    // 默认不覆盖已有目标；这里把副本放进刚创建的任务目录，目标还不存在。
    const bool copied = fs::copy_file(source, copy);

    assert(copied && fs::file_size(copy) == fs::file_size(source));

    std::error_code error;
    fs::copy(source, directory.path() / "another.C", error);
    if (error) return 3;

    // 这里只知道查询那一刻的文件状态；查询之后，其他进程仍可能修改文件。
    const auto status = fs::status(source);

    assert(fs::is_regular_file(status) && fs::status_known(status));

    std::cout << "regular source: " << std::boolalpha << fs::is_regular_file(status) << '\n';

    std::vector<fs::path> paths;
    for (const fs::directory_entry& entry : fs::directory_iterator{directory.path()})
        paths.push_back(entry.path().filename());

    // 目录遍历顺序不固定，先把路径排序，再按固定顺序显示。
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

    // remove 返回有没有删掉对象；对象本来就不存在时，false 不一定是错误。
    const bool removed = fs::remove(copy);

    assert(removed && !fs::exists(copy));

    const bool absent = fs::exists(directory.path() / "missing", error);

    assert(!absent && !error);

    std::cout << "absent path: false; error: false\n";

    // 文件不存在时先检查错误码，不能把出错时的返回值当成文件大小。
    const auto invalid_size = fs::file_size(directory.path() / "missing", error);
    (void)invalid_size;

    assert(error);

    std::cout << "missing file_size error: true\n";

    try { (void)fs::file_size(directory.path() / "missing"); }
    catch (const fs::filesystem_error&) { std::cout << "throwing overload: filesystem_error\n"; }
}
