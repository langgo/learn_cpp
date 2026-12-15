#ifndef CPP_INTERACTIVE_C_LANGUAGE_LINKAGE_ADJUST_H
#define CPP_INTERACTIVE_C_LANGUAGE_LINKAGE_ADJUST_H

// C++ 需要语言链接说明；C 编译器只看到普通 C 函数声明。
#ifdef __cplusplus
extern "C" {
#endif

int adjust(int value);

#ifdef __cplusplus
}
#endif

#endif
