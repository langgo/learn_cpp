# 字符统计

用 [`字符数`](characters) 统计 Unicode 标量值。
[`字节长度`](str::len) 统计 UTF-8 字节数。

```rust
# use lesson::characters;
assert_eq!(characters("中"), 1);
```
