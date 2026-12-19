// SAFETY: 本独立程序使用唯一前缀符号，没有其他定义使用这个名称。
#[unsafe(no_mangle)]
pub extern "C" fn rust_course_resources_061_value() -> i32 { 6 }
fn main() {
    println!("value={}", rust_course_resources_061_value());
}
