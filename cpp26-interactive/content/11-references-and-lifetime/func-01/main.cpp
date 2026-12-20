#include <iostream>

bool take(int &stock, int amount) {
    // 所有检查都在写入之前，失败不修改库存。
    if (stock < 0 || amount < 0 || amount > stock) {
        return false;
    }
    stock -= amount;
    return true;
}

int main() {
    int stock{5};
    const bool first = take(stock, 3);
    std::cout << std::boolalpha << "first: " << first << " stock: " << stock << "\n";
    const bool second = take(stock, 4);
    std::cout << "second: " << second << " stock: " << stock << "\n";
}
