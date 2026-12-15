#include "widget.hpp"

class Widget::Impl {
  public:
    int value{42};
};

Widget::Widget() : impl_(std::make_unique<Impl>()) {
}
Widget::~Widget() = default;
Widget::Widget(Widget &&) noexcept = default;
Widget &Widget::operator=(Widget &&) noexcept = default;

int Widget::value() const {
    return impl_->value;
}
