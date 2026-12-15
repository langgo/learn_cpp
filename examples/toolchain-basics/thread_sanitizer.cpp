#include <iostream>
#include <thread>

int main()
{
    int answer = 0;
    std::thread worker([&answer] { answer = 42; });
    // join 返回后再读取工作线程写入的值。
    worker.join();
    std::cout << "answer = " << answer << '\n';
}
