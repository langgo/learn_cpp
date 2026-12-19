use std::sync::atomic::{AtomicUsize, Ordering};
fn main() {
    let value = AtomicUsize::new(7);
    let mut expected = 7;
    let mut completed = false;
    for _ in 0..8 {
        match value.compare_exchange_weak(expected, expected + 1, Ordering::Relaxed, Ordering::Relaxed) {
            Ok(_) => { completed = true; break; }
            Err(observed) => { expected = observed; }
        }
    }
    let final_value = value.load(Ordering::Relaxed);
    assert!((completed && final_value == 8) || (!completed && final_value == 7));
    println!("完成或有限退出的状态一致 true");
}
