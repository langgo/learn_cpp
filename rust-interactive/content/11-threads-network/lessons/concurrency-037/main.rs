use std::sync::atomic::{AtomicUsize, Ordering};
fn main() {
    let initial = 7;
    let value = AtomicUsize::new(initial);
    match value.try_update(Ordering::Relaxed, Ordering::Relaxed, |old| old.checked_add(1)) {
        Ok(old) => println!("成功旧值 {old} 新值 {}", value.load(Ordering::Relaxed)),
        Err(observed) => println!("拒绝更新 保持上限 {}", observed == usize::MAX && value.load(Ordering::Relaxed) == usize::MAX),
    }
}
