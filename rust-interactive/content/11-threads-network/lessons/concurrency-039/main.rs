use std::{sync::atomic::{AtomicUsize, Ordering}, thread};
fn main() {
    let x = AtomicUsize::new(0);
    let y = AtomicUsize::new(0);
    let ordering = Ordering::SeqCst;
    let (a, b) = thread::scope(|scope| {
        let first = scope.spawn(|| {
            x.store(1, ordering);
            y.load(ordering)
        });
        let second = scope.spawn(|| {
            y.store(1, ordering);
            x.load(ordering)
        });
        {let first_result=first.join();let second_result=second.join();(first_result.expect("first failed after both joins"),second_result.expect("second failed after both joins"))}
    });
    if ordering == Ordering::SeqCst { assert!(a != 0 || b != 0); }
    println!("排序保证排除双零 {}", ordering == Ordering::SeqCst);
    println!("最终 {} {}", x.load(Ordering::Relaxed), y.load(Ordering::Relaxed));
}
