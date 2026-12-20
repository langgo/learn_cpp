#include <iostream>
#include <queue>

int main() {
    std::queue<int> jobs;
    jobs.push(10);
    jobs.push(20);
    std::cout << jobs.front() << " " << jobs.back() << "\n";
    while (!jobs.empty()) {
        int job = jobs.front(); // 复制任务值后再删除原元素。
        jobs.pop();
        std::cout << job << " ";
    }
    std::cout << "\n";
}
