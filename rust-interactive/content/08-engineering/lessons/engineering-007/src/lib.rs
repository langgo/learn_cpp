/// 返回输入的两倍。
///
/// ```
/// assert_eq!(lesson::double(3), 6);
/// ```
pub fn double(value: i32) -> i32 { value * 2 }

#[doc(hidden)]
pub fn helper(value: i32) -> i32 { value + 1 }
