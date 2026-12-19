use std::{sync::atomic::{AtomicBool, AtomicUsize, Ordering}, thread};
fn main() {
    let data = AtomicUsize::new(0);
    let ready = AtomicBool::new(false);
    let acquire = Ordering::Acquire;
    thread::scope(|scope| {
        let handle = scope.spawn(|| {
            data.store(42, Ordering::Relaxed);
            ready.store(true, Ordering::Release);
        });
        for _ in 0..100 {
            if ready.load(acquire) {
                let seen = data.load(Ordering::Relaxed);
                if acquire == Ordering::Acquire { assert_eq!(seen, 42); }
                break;
            }
        }
        handle.join().unwrap();
    });
    println!("读取发布值的同步保证 {}", acquire == Ordering::Acquire);
    println!("回收后数据 {}", data.load(Ordering::Relaxed));
}
