/*
文件：examples/13_algorithms/13_03_01_cpp20_file_word_sort_and_cleanup.cpp
示例：文件单词排序、相邻去重与目录清理
作用：创建临时目录并写入四个单词。读出、排序、去掉重复 pear，写回三行文本后读回核对，退出时清理目录。
知识点：
  - 流迭代器用 >> 读取单词，读过的输入不能再当成新输入重读。
  - 先排序让重复单词相邻，再用 unique_copy 输出每个单词一次。
  - 打开、读取和关闭文件都可能失败，需要分别检查。
  - TaskDirectory 负责在销毁时清理自己的目录；清理失败不抛出新异常。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §13.3.1，原书第 179—181 页。
*/

#include <cassert>

import std;

// 本类负责清理自己成功创建的临时目录，禁止复制；对象销毁时尝试删除目录及其内容。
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

    // 只尝试清理自己的目录；清理失败也不抛出新异常，以免干扰原来正在处理的错误。
    ~TaskDirectory() noexcept
    {
        // 文件系统错误放进 error_code；其他可能抛出的异常也由 catch 接住。
        try {
            std::error_code error;
            std::filesystem::remove_all(path_, error);
        } catch (...) {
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

    // 先把所有单词存进 vector 再排序；读取流的迭代器不能直接跳到任意单词，不能交给 sort。
    std::ranges::sort(words);
    std::ofstream output{target};
    if (!output) throw std::runtime_error{"output open failed"};
    std::ranges::unique_copy(words, std::ostream_iterator<std::string>{output, "\n"});

    // 关闭时还会把缓冲内容写入文件，可能在这时失败，所以 close 后继续检查。
    output.close();
    if (!output) throw std::runtime_error{"output failed"};
    std::ifstream result{target};

    // 逐字符读回文件，连换行一起检查，确认文件里实际写了什么。
    const std::string content{std::istreambuf_iterator<char>{result}, std::istreambuf_iterator<char>{}};

    assert(content == "apple\nbanana\npear\n");

    std::cout << content;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';

    return 1;
}
