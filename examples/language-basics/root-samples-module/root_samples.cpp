// 模块实现单元；module 声明使本文件的定义属于 root_samples。
// 最低标准：C++23；需要 std 和 root_samples 的预编译接口。

module root_samples;
import std;

RootSamples::RootSamples(std::array<double, 3> samples)
    : samples_{samples}
{
}

const double& RootSamples::operator[](std::size_t index) const
{
    return samples_.at(index);
}

std::size_t RootSamples::size() const noexcept
{
    return samples_.size();
}
