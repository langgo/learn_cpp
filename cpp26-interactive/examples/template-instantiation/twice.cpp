#include "twice.hpp"

template <class T> T twice(T value) {
    return value + value;
}
// 显式实例化定义：在能看见模板定义的位置生成 int 实例。
template int twice<int>(int);
