/*
文件：examples/11_io_and_filesystem/11_07_02_file_stream_raii_and_open_checks.cpp
示例：写入、读回并改写文件
作用：在临时目录中写入一行文本，读回检查，再改写首字符，并验证打开不存在的文件会失败。
知识点：
  - 文件流销毁时会关闭文件；重要输出可先 close，再检查是否有错误。
  - binary 关闭平台文本转换，但 << 仍按文本写入，不会写出原始对象字节。
  - 双向流切换到读取前，本例先 flush，再把读位置移回开头。
  - TaskDirectory 只尝试清理自己创建的目录，清理失败不会抛出异常。
背景与标准：
  对应《A Tour of C++》第三版 §11.7.2；原书第 147—147 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

// 负责清理自己创建的临时目录；不能复制或移动，避免多个对象负责删除同一目录。
class TaskDirectory {
    std::filesystem::path path_;
    // 创建目录成功后才设为 true；销毁时仅当它为 true 才尝试清理这个目录。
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
    const TaskDirectory directory{"tour3_11_07_02"};
    const auto file = directory.path() / "record.bin";
    {
        // binary 不做平台文本换行转换；这里仍把 Hello, file! 当字符文本写入。
        std::ofstream output{file, std::ios::binary};
        if (!output) return 1;
        output << "Hello, file!\n";

        // 主动 close 后检查流状态，才能知道最后一次缓冲写入或关闭有没有失败。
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

    // 先把 h 的写入刷新，再移回文件开头读取，检查首字符已经改成 h。
    both.flush();
    both.seekg(0);
    char first = '\0';
    if (!both.get(first)) return 6;

    assert(first == 'h');

    both.close();
    if (!both) return 7;

    std::cout << "read: " << line << '\n' << "read/write first: " << first << '\n';

    // 这里没有要求流在出错时抛异常；打开失败会记在状态中，可以用 !missing 检查。
    std::ifstream missing{directory.path() / "missing"};

    assert(!missing);

    std::cout << "missing file detected: true\n";
}
