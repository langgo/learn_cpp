#ifndef CPP_COURSE_TWICE_HPP
#define CPP_COURSE_TWICE_HPP

template <class T> T twice(T value);
// 显式实例化声明：int 的实例由另一个翻译单元提供。
extern template int twice<int>(int);

#endif
