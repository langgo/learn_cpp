use std::sync::atomic::{AtomicBool, Ordering};
fn main() {
    let flag = AtomicBool::new(false);
    let mut previous = std::thread::scope(|scope| {
        let first = scope.spawn(|| flag.fetch_xor(true, Ordering::Relaxed));
        let second = scope.spawn(|| flag.fetch_xor(true, Ordering::Relaxed));
        {let first_result=first.join();let second_result=second.join();[first_result.expect("first failed after both joins"),second_result.expect("second failed after both joins")]}
    });
    previous.sort();
    println!("previous={previous:?} final={}", flag.load(Ordering::Relaxed));
}
