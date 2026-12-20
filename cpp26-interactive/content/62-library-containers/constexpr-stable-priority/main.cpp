#include <algorithm>
#include <array>
#include <iostream>

struct Rule {
    int priority;
    char name;
};

constexpr auto make_rules() {
    std::array<Rule, 4> rules{{{3, 'a'}, {5, 'x'}, {3, 'b'}, {5, 'y'}}};
    // 相同优先级按原配置顺序交付。
    std::stable_sort(rules.begin(), rules.end(), [](const Rule &a, const Rule &b) {
        return a.priority > b.priority;
    });
    return rules;
}

constexpr auto rules = make_rules();
static_assert(rules.size() == 4);

int main() {
    for (const Rule &rule : rules) {
        std::cout << rule.name;
    }
    std::cout << '\n';
}
