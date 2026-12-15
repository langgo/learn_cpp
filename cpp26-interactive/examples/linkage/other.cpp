#include "state.hpp"

namespace linkage_example {
namespace {
// 匿名命名空间中的名字只在当前翻译单元表示这个对象。
int internal_limit{5};
}

const int *external_address_from_other() {
    return &external_limit;
}
const int *inline_address_from_other() {
    return &inline_limit;
}
const int *internal_address_from_other() {
    return &internal_limit;
}
}
