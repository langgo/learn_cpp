#include <cstddef>
#include <cstdio>
#include <new>

struct Ticket {
    ~Ticket() {
        std::puts("close");
    }

    static void *operator new(std::size_t size) {
        return ::operator new(size);
    }

    static void operator delete(void *p) noexcept {
        std::puts("ordinary delete");
        ::operator delete(p);
    }

#if !defined(OMIT_DESTROYING_DELETE)
    static void operator delete(Ticket *p, std::destroying_delete_t) noexcept {
        std::puts("destroying delete");
        // 选中这个重载时，由它显式调用析构函数。
        p->~Ticket();
        ::operator delete(p);
    }
#endif
};

int main() {
    // 默认的 delete 表达式会选择销毁式释放函数。
    delete new Ticket;
}
