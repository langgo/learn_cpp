use std::sync::atomic::{AtomicUsize, Ordering};
fn read(value: &AtomicUsize, ordering: Ordering) -> usize {
    value.load(ordering)
}
fn main() {
    let value = AtomicUsize::new(0);
    let shared = &value;
    shared.store(7, Ordering::Release);
    let observed = read(shared, Ordering::Acquire);
    println!("读值 {observed}");
}
