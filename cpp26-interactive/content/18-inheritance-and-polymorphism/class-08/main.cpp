#include <iostream>
#include <type_traits>

struct Base {
    int value{4};

  protected:
    int doubled() const {
        return value * 2;
    }
};
struct Public : Base {
    int inspect() const {
        return doubled();
    }
};
class Private : private Base {
  public:
    int inspect() const {
        return doubled();
    }
};

int main() {
    Public first;
    Private second;
    // 可访问且无歧义的 public 基类允许外部上行转换。
    const Base &base = first;
    std::cout << base.value << " " << first.inspect() << " " << second.inspect()
              << "\n";
    std::cout << std::boolalpha << std::is_convertible<Public *, Base *>::value << " "
              << std::is_convertible<Private *, Base *>::value << "\n";
}
