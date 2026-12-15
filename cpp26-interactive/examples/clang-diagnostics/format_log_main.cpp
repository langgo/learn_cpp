#include "format_log.hpp"

#include <cstddef>

int main() {
    const std::size_t length = 24;
#ifdef COURSE_BAD_LOG_FORMAT
    // 编译错误：开启公共声明的格式检查后，%d 与 size_t 不匹配。
    write_log("bytes=%d\n", length);
#else
    write_log("bytes=%zu\n", length);
#endif
}
