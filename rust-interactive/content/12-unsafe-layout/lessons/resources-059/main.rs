// SAFETY契约: len()返回的长度必须等于随后as_slice()返回切片的长度；在同一共享借用内保持此关系。
unsafe trait ExactLen {
    fn len(&self) -> usize;
    fn as_slice(&self) -> &[i32];
}
struct Values([i32; 2]);
// SAFETY: 两个方法都直接来自同一个数组，长度和切片始终一致。
unsafe impl ExactLen for Values {
    fn len(&self) -> usize { self.0.len() }
    fn as_slice(&self) -> &[i32] { &self.0 }
}
fn checked<T: ExactLen>(values: &T, index: usize) -> Option<i32> {
    if index >= values.len() { return None; }
    // SAFETY: unsafe trait保证长度一致，切片保证初始化与存活，index已检查。
    Some(unsafe { *values.as_slice().as_ptr().add(index) })
}
fn main() {
    let values = Values([4, 8]);
    println!("len={}; value={:?}", values.len(), checked(&values, 1));
}
