// SAFETY契约: 调用者提供存活、对齐且初始化的i32指针，并保证读取无冲突访问。
unsafe fn read(pointer: *const i32) -> i32 {
    unsafe { *pointer }
}
fn main() {
    let value = 9i32;
    // SAFETY: 指针来自当前存活的value，仅用于共享读取。
    let result = unsafe { read(&raw const value) };
    println!("result={result}");
}
