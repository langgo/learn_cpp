// 对应《A Tour of C++》第三版 §7.2，书第 88 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：参数化类型。
#include <cassert>
import std;

template<typename T>
class Vector {
public:
    explicit Vector(int size);
    ~Vector() { delete[] elem_; }
    // 原书省略拷贝、移动操作；本例禁用它们，避免默认浅拷贝重复释放。
    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;
    T& operator[](int index)
    {
        if (index < 0 || size_ <= index) throw std::out_of_range{"Vector::operator[]"};
        return elem_[index];
    }
    const T& operator[](int index) const;
    int size() const { return size_; }
    T* data() { return elem_; }
    const T* data() const { return elem_; }
private:
    T* elem_;
    int size_;
};

template<typename T>
Vector<T>::Vector(int size)
{
    if (size < 0) throw std::length_error{"Vector constructor: negative size"};
    // 保留原书默认初始化；读取标量前必须先赋值。
    elem_ = new T[size];
    size_ = size;
}

template<typename T>
const T& Vector<T>::operator[](int index) const
{
    if (index < 0 || size_ <= index) throw std::out_of_range{"Vector::operator[]"};
    return elem_[index];
}

template<typename T>
T* begin(Vector<T>& values) { return values.data(); }
template<typename T>
T* end(Vector<T>& values) { return values.data() + values.size(); }
template<typename T>
const T* begin(const Vector<T>& values) { return values.data(); }
template<typename T>
const T* end(const Vector<T>& values) { return values.data() + values.size(); }

int main()
{
    Vector<char> chars(200);
    Vector<std::string> words(17);
    Vector<std::list<int>> lists(45);
    chars[0] = 'C';
    words[0] = "generic";
    words[1] = "vector";
    lists[0].push_back(7);
    const auto& read_only = words;
    // 展示赋过值的两项；所有 17 项均可按范围 for 遍历。
    std::cout << read_only[0] << '\n' << read_only[1] << '\n';
    int visited = 0;
    for (const auto& word : read_only) { static_cast<void>(word); ++visited; }
    assert(visited == 17 && chars.size() == 200 && lists.size() == 45);
    Vector<int> empty(0);
    assert(begin(empty) == end(empty));
    bool negative_rejected = false;
    try { Vector<int> bad(-1); }
    catch (const std::length_error&) { negative_rejected = true; }
    bool bounds_rejected = false;
    try { static_cast<void>(words[words.size()]); }
    catch (const std::out_of_range&) { bounds_rejected = true; }
    assert(negative_rejected && bounds_rejected && chars[0] == 'C');
    std::cout << "nested=" << lists[0].front() << " empty=" << empty.size() << '\n';
    std::cout << "negative/bounds rejected\n";
    Vector<bool> bits(1);
    bits[0] = true;
    const auto& read_only_bits = bits;
    // 裸 bool 数组返回真正的 bool 引用，没有标准 vector<bool> 的代理。
    const bool bit = read_only_bits[0];
    assert(bit);
    std::cout << std::boolalpha << "bit=" << bit << '\n';
}
