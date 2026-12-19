fn first_two(values: &[i32]) -> Option<&[i32]> {
    if values.len() < 2 { return None; }
    // SAFETY: 输入切片保证同一存活分配、对齐、初始化；范围检查后取前两项，返回寿命绑定输入，不修改元素。
    Some(unsafe { std::slice::from_raw_parts(values.as_ptr(), 2) })
}
fn main() {
    let values = [4, 8, 12];
    println!("selected={:?}", first_two(&values));
    let empty: &[i32] = &[];
    println!("short={:?} empty={}", first_two(&[]), empty.len());
}
