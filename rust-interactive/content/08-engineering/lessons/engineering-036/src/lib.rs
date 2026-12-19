/// 合法调用只要求编译。
/// ```no_run
/// assert_eq!(lesson::double(2), 5);
/// ```
/// 类型错误应被拒绝。
/// ```compile_fail,E0308
/// let _: i32 = lesson::double("two");
/// ```
pub fn double(value: i32) -> i32 { value * 2 }
