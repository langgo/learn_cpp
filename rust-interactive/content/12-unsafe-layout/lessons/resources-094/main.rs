use std::cell::UnsafeCell;
use std::mem::size_of;
fn main() {
    let cell = UnsafeCell::new(10_i32);
    println!("size={} same={}", size_of::<UnsafeCell<i32>>(), size_of::<UnsafeCell<i32>>() == size_of::<i32>());
    unsafe {
        // SAFETY: 单线程、存活且初始化的i32，没有内部值的其他引用或并发访问。
        *cell.get() += 5;
    }
    // SAFETY: 前次写入已结束；这里复制读取有效i32，没有冲突引用。
    println!("value={}", unsafe { *cell.get() });
}
