use std::sync::atomic::{AtomicUsize, Ordering};
fn main() {
    let value = AtomicUsize::new(5);
    let expected = 5;
    println!("首次 {:?}", value.compare_exchange(expected, 8, Ordering::AcqRel, Ordering::Acquire));
    println!("再次 {:?}", value.compare_exchange(5, 9, Ordering::AcqRel, Ordering::Acquire));
    println!("最终 {}", value.load(Ordering::Relaxed));
}
