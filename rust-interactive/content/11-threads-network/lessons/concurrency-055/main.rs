use std::sync::atomic::{AtomicI32, Ordering};
fn main() {
    let limit = AtomicI32::new(3);
    let old = limit.fetch_max(5, Ordering::Relaxed);
    println!("old={old} now={}", limit.load(Ordering::Relaxed));
    let old = limit.fetch_max(2, Ordering::Relaxed);
    println!("old={old} now={}", limit.load(Ordering::Relaxed));
    let old = limit.fetch_min(4, Ordering::Relaxed);
    println!("old={old} now={}", limit.load(Ordering::Relaxed));
}
