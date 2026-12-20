#include <cstdlib>
#include <iostream>

struct Marker {
    const char *label;
    ~Marker() {
        std::cout << label << '\n';
    }
};

int main() {
    static Marker saved{"saved"};
    // 在 saved 完成初始化之后登记回调。
    if (std::atexit([] {
            std::cout << "flush\n";
        }) != 0) {
        return EXIT_FAILURE;
    }
    Marker local{"local"};
    const bool direct = false;
    if (direct) {
        std::exit(EXIT_SUCCESS);
    }
    return EXIT_SUCCESS;
}
