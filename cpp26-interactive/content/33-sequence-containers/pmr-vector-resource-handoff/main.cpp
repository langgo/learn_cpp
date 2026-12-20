#include <iostream>
#include <memory_resource>
#include <new>
#include <utility>
#include <vector>

int main() {
    std::pmr::unsynchronized_pool_resource source_pool;
    std::pmr::vector<int> inbox{{3, 5}, &source_pool};
    std::pmr::vector<int> active{std::pmr::null_memory_resource()};
    const auto *original_resource = active.get_allocator().resource();
    try {
        // 两边资源不等时，目标仍须使用自己的资源。
        active = std::move(inbox);
        const auto *current_resource = active.get_allocator().resource();
        std::cout << (current_resource == original_resource) << ' '
                  << (current_resource == &source_pool) << ' ' << active[0] << ' '
                  << active[1] << '\n';
    } catch (const std::bad_alloc &) {
        std::cout << "unavailable\n";
    }
}
