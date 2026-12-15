// 03_01 的独立模块组织对照，保留类名、类型与原数据任务。
// 最低标准：C++23（标准库模块）；模块语言机制本身从 C++20 起支持。

export module root_samples;
import std;

export class RootSamples {
public:
    explicit RootSamples(std::array<double, 3> samples);
    const double& operator[](std::size_t index) const;
    std::size_t size() const noexcept;

private:
    std::array<double, 3> samples_;
};
