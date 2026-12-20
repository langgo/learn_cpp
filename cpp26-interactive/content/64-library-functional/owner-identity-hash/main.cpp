#include <iostream>
#include <memory>
#include <unordered_set>
#include <version>

struct Whole {
    int first = 3;
    int second = 7;
};

int main() {
#if __cpp_lib_smart_ptr_owner_equality >= 202306L
    const auto owner = std::make_shared<Whole>();
    const std::shared_ptr<int> a{owner, &owner->first};
    const std::shared_ptr<int> b{owner, &owner->second};
    // 别名访问不同字段，但共享 Whole 的同一所有权组。
    std::unordered_set<std::shared_ptr<int>, std::owner_hash, std::owner_equal> groups;
    groups.insert(a);
    groups.insert(b);
    std::cout << std::boolalpha << (a == b) << ' ' << std::owner_equal{}(a, b) << ' '
              << groups.size() << '\n';
#else
    std::cout << "owner identity hashing unsupported\n";
#endif
}
