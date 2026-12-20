#include <iostream>

#if defined(CPP26_USE_REACH_MODULE)
import reach;
#else
struct Hidden {
    int value;
};
Hidden make_hidden() {
    return Hidden{7};
}
int read_hidden(Hidden value) {
    return value.value;
}
#endif

int main() {
    // 真模块路径中 Hidden 的名字不可见，但返回类型的语义信息仍可达。
    auto value = make_hidden();
    std::cout << read_hidden(value) << '\n';
}
