#include <iostream>

class Device;

bool has_device(const Device *device) {
    // 声明指针和比较空值不需要知道 Device 的大小或成员。
    return device != nullptr;
}

class Device {
  public:
    int value{7};
};

int read(const Device &device) {
    return device.value;
}

int main() {
    Device device;
    std::cout << std::boolalpha << has_device(&device) << ' ' << read(device) << '\n';
}
