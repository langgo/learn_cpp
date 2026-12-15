#include "calc.hpp"

// 被调用的定义必须参与链接，头文件只声明接口。
namespace calc {
long long add(long long left, long long right) {
    return left + right;
}
long long multiply(long long left, long long right) {
    return left * right;
}
}
