use std::sync::atomic::{AtomicUsize, Ordering};
fn main() {
    let mut count = AtomicUsize::new(5);
    {
        let value = count.get_mut();
        *value += 3;
    }
    println!("atomic={}", count.load(Ordering::Relaxed));
    let value = count.into_inner();
    println!("owned={value}");
}
