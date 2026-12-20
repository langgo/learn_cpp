#include <cstdio>

template <bool Audited> struct AuditTrail {
    ~AuditTrail()
        requires(Audited)
    {
        std::puts("audit cleanup");
    }

    ~AuditTrail() {
        std::puts("plain cleanup");
    }
};

int main() {
    // 始终用同一个模板实参，实验只改候选析构的约束。
    AuditTrail<true> guard;
    std::puts("use guard");
}
