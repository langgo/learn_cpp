#include <iostream>

struct Session {
    virtual ~Session() = default;
};

struct Remote : Session {};

int main() {
    Remote remote;
    Session *session = &remote;
#ifdef COURSE_CHECK_TYPE
    // 编译错误：关闭 RTTI 时，Clang 拒绝这次运行时向下转换。
    std::cout << (dynamic_cast<Remote *>(session) == &remote) << '\n';
#else
    // void* 形式取得最派生对象的地址。
    std::cout << (dynamic_cast<void *>(session) == static_cast<void *>(&remote))
              << '\n';
#endif
}
