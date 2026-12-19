use std::sync::atomic::{AtomicU32, Ordering};

fn main() {
    let mut value = 5u32;
    let atomic = AtomicU32::from_mut(&mut value);
    let old = atomic.fetch_add(3, Ordering::Relaxed);
    println!("old={old} value={value}");
    let mut cells = [1u32, 2];
    let second = AtomicU32::from_mut(&mut cells[1]);
    second.fetch_add(10, Ordering::Relaxed);
    println!("cells={:?}", cells);
}
