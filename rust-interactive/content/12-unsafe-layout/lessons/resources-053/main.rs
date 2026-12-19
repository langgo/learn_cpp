fn checked(values: &[i32], index: usize) -> Option<i32> {
    if index >= values.len() { return None; }
    // SAFETY: 切片保证存活、初始化和对齐，边界检查保证index在切片内；这里只复制读取。
    Some(unsafe { *values.as_ptr().add(index) })
}
fn main() {
    let values = [10, 20];
    println!("selected={:?}", checked(&values, 1));
    println!("outside={:?}", checked(&values, 2));
}
