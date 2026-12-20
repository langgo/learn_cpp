#include <iostream>
#include <utility>
#include <vector>

class Entry {
  public:
    explicit Entry(int number) : number_{number} {
        std::cout << "direct " << number_ << '\n';
    }

    Entry(const Entry &other) : number_{other.number_} {
        std::cout << "copy " << number_ << '\n';
    }

    Entry(Entry &&other) : number_{other.number_} {
        std::cout << "move " << number_ << '\n';
    }

  private:
    int number_;
};

void trace_append() {
    std::vector<Entry> entries;
    // 预留足够容量，只观察新元素的构造。
    entries.reserve(4);
    Entry entry{7};
    entries.push_back(entry);
    entries.push_back(std::move(entry));
    entries.emplace_back(8);
    entries.emplace_back(entries.front());
}

int main() {
    std::vector<int> values{1, 2};
    // 追加增加元素数量；容量不足时重新分配，既有元素借用会失效。
    values.push_back(3);
    // 当前容器确定非空，可以读取末尾；预留容量本身不会创建元素。
    std::cout << values.size() << " " << values.back() << "\n";
    trace_append();
}
