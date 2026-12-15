#include <iostream>
#include <type_traits>

int answer() {
    return 42;
}

int main() {
    const int number{7};
    const int *const fixed = &number;
    int values[]{1, 2};
    auto pointer = fixed;
    auto array_pointer = values;
    auto function_pointer = answer;
    // 普通 auto 按值推导，数组和函数在这里退化为指针。
    std::cout << std::boolalpha << std::is_same<decltype(pointer), const int *>::value
              << ' ' << std::is_same<decltype(array_pointer), int *>::value << ' '
              << std::is_same<decltype(function_pointer), int (*)()>::value << '\n';
    std::cout << *pointer << ' ' << array_pointer[1] << ' ' << function_pointer()
              << '\n';
}
