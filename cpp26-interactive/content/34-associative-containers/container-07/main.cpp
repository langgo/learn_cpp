#include <iostream>
#include <unordered_set>
#include <unordered_map>

int main() {
    std::unordered_set<int> keys{3, 1, 3};
    std::unordered_map<int, int> values{{1, 20}};
    int *borrowed = &values.at(1);
    const auto old_buckets = values.bucket_count();
    if (old_buckets == values.max_bucket_count())
        return 1;
    // 请求超过原桶数，重哈希后元素指针仍有效。
    values.rehash(old_buckets + 1);
    std::cout << keys.size() << " " << *borrowed << " " << std::boolalpha
              << (values.bucket_count() > old_buckets) << "\n";
    std::unordered_multiset<int> repeated{1, 1, 2};
    std::unordered_multimap<int, int> records{{1, 7}, {2, 30}, {1, 9}};
    std::cout << repeated.count(1) << " " << records.count(1) << "\n";
    const auto group = records.equal_range(1);
    int total = 0;
    for (auto it = group.first; it != group.second; ++it)
        total += it->second;
    std::cout << "key 1 total: " << total << '\n';
    values.erase(1); // 被删元素的 borrowed 现在失效，之后不再读取它。
    std::cout << values.empty() << "\n";
}
