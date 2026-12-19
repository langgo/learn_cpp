use std::{sync::atomic::{AtomicBool, Ordering}, thread, time::Duration};
fn main() {
    let ready = AtomicBool::new(false);
    let waiter = thread::current();
    let notifications = 1;
    thread::scope(|scope| {
        let handle = scope.spawn(|| {
            ready.store(true, Ordering::Release);
            for _ in 0..notifications { waiter.unpark(); }
        });
        for _ in 0..4 {
            if ready.load(Ordering::Acquire) { break; }
            thread::park_timeout(Duration::from_millis(1));
        }
        handle.join().unwrap();
    });
    println!("最终就绪 {}", ready.load(Ordering::Acquire));
}
