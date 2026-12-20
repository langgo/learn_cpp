#include <iostream>

class Cell {
    int value_{7};

  public:
    int &value() {
        std::cout << "mutable access\n";
        return value_;
    }
    const int &value() const {
        std::cout << "const access\n";
        return value_;
    }
};

int main() {
    Cell cell;
    int &editable = cell.value();
    editable = 9;
    const Cell &view = cell;
    // 相同对象经 const 访问路径调用，选中 const 成员函数。
    const int &readonly = view.value();
    std::cout << editable << ' ' << readonly << '\n';
}
