#include <iostream>
#include <memory>

#ifdef COURSE_TRACE_PRIVATE_DELETER
class Session {
    ~Session() {
        std::cout << "destroy session\n";
    }

  public:
    Session() = default;

    static std::shared_ptr<Session> open() {
        return std::shared_ptr<Session>(new Session, [](Session *session) {
            delete session;
        });
    }
};
#endif

int main() {
    auto owner = std::make_shared<int>(7);
    // 观察关系不增加强引用数，不能单独保证整数继续存活。
    std::weak_ptr<int> observer = owner;
    // 成功取得的临时所有者在整个条件语句期间保护对象。
    if (auto locked = observer.lock())
        std::cout << *locked << "\n";
    // 条件语句中的临时所有者已销毁；现在释放最后一个强引用。
    owner.reset();
    std::cout << std::boolalpha << observer.expired() << "\n";
#ifdef COURSE_TRACE_PRIVATE_DELETER
    auto session = Session::open();
    session.reset();
#endif
}
