fn main() {
    let mut value = 5i32;
    let pointer = &raw mut value;
    unsafe {
        // SAFETY: pointer来自存活、对齐且已初始化的value，此期间无冲突引用。
        *pointer += 3;
    }
    println!("value={value}");
}
