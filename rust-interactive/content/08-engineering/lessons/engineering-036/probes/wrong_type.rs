// 编译错误：字符串实参不满足 i32 参数类型。
fn double(value: i32) -> i32 { value * 2 }
fn main() { let _: i32 = double("two"); }
