#include <iostream>
#include <utility>

class Box {
    int *pointer_;

  public:
    explicit Box(int value) : pointer_(new int{value}) {
    }
    ~Box() {
        delete pointer_;
    }
    Box(const Box &other)
        : pointer_(other.pointer_ ? new int{*other.pointer_} : nullptr) {
    }
    Box(Box &&other) noexcept : pointer_(other.pointer_) {
        other.pointer_ = nullptr;
    }
    Box &operator=(const Box &other) {
        // 先复制再交换，复制失败时当前对象保持不变。
        Box temporary(other);
        swap(temporary);
        return *this;
    }
    Box &operator=(Box &&other) noexcept {
        if (this != &other) {
            delete pointer_;
            pointer_ = other.pointer_;
            other.pointer_ = nullptr;
        }
        return *this;
    }
    void swap(Box &other) noexcept {
        std::swap(pointer_, other.pointer_);
    }
    void set(int value) {
        if (pointer_)
            *pointer_ = value;
    }
    int value() const {
        return pointer_ ? *pointer_ : -1;
    }
};

int main() {
    Box first{7};
    Box copied = first;
    copied.set(9);
    std::cout << "copy: " << first.value() << " " << copied.value() << "\n";
    Box *alias = &first;
    first = *alias;
    first = std::move(*alias);
    std::cout << "self: " << first.value() << "\n";
    Box moved = std::move(copied);
    Box assigned{1};
    assigned = moved;
    Box target{2};
    target = std::move(moved);
    std::cout << "move: " << first.value() << " " << copied.value() << " "
              << assigned.value() << " " << moved.value() << " " << target.value()
              << "\n";
}
