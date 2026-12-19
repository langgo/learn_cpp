use std::ffi::c_int;
// SAFETY: 目标平台C库提供abs，使用C ABI和c_int参数、返回类型。
unsafe extern "C" {
    fn abs(value: c_int) -> c_int;
}
fn main() {
    let input: c_int = -7;
    // SAFETY: -7的绝对值可用c_int表示，不是c_int::MIN。
    let result = unsafe { abs(input) };
    println!("abs={result}");
}
