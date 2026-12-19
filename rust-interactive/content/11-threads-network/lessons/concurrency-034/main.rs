use std::sync::atomic::{AtomicUsize, Ordering};
fn main() {
    let flags = AtomicUsize::new(1);
    let old_or = flags.fetch_or(2, Ordering::Relaxed);
    println!("置位旧值 {old_or} 新值 {}", flags.load(Ordering::Relaxed));
    let old_swap = flags.swap(0, Ordering::Relaxed);
    println!("替换旧值 {old_swap} 新值 {}", flags.load(Ordering::Relaxed));
}
