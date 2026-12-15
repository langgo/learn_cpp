#include "format_log.hpp"

#include <cstdarg>
#include <cstdio>

void write_log(const char *fmt, ...) {
    // 转发参数。调用点是否接受格式检查取决于公共声明。
    std::va_list args;
    va_start(args, fmt);
    std::vprintf(fmt, args);
    va_end(args);
}
