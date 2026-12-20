#include <iostream>
#include <memory_resource>
#include <vector>
#include <cstddef>

int main() {
    alignas(std::max_align_t) std::byte buffer[1024]{};
    std::pmr::monotonic_buffer_resource arena{buffer, sizeof(buffer),
                                              std::pmr::null_memory_resource()};
    {
        std::pmr::vector<int> values{&arena};
        values.reserve(2);
        values.push_back(7);
        values.push_back(9);
        std::cout << values.size() << "\n";
    }
    // 容器已结束生命，再释放该资源持有的块。
    arena.release();
}
