#ifndef CPP_INTERACTIVE_FORMAT_LOG_HPP
#define CPP_INTERACTIVE_FORMAT_LOG_HPP

#ifdef COURSE_CHECK_LOG_FORMAT
[[gnu::format(printf, 1, 2)]]
#endif
void write_log(const char *fmt, ...);

#endif
