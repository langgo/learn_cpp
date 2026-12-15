#ifndef CPP_COURSE_WIDGET_HPP
#define CPP_COURSE_WIDGET_HPP

#include <memory>

class Widget {
  public:
    Widget();
    ~Widget();
    Widget(const Widget &) = delete;
    Widget &operator=(const Widget &) = delete;
    Widget(Widget &&) noexcept;
    Widget &operator=(Widget &&) noexcept;
    int value() const;

  private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

#endif
