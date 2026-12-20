#include <iostream>
#include <algorithm>
#include <vector>
#include <string>

struct Person {
    std::string name;
    int age;
};

int main() {
    std::vector<Person> people{{"Ada", 36}, {"Grace", 85}, {"Linus", 30}};
    // 空花括号采用默认比较，成员指针提供比较字段；重排的是完整对象。
    std::ranges::sort(people, {}, &Person::age);
    // 名字与年龄仍保持对应，相同年龄的相对次序则没有稳定保证。
    for (const auto &person : people)
        std::cout << person.name << ":" << person.age << " ";
    std::cout << "\n";
}
