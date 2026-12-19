use std::{sync::{Barrier, atomic::{AtomicUsize, Ordering}}, thread};
fn main() {
    let counter = AtomicUsize::new(0);
    let gate = Barrier::new(2);
    let atomic_update = true;
    thread::scope(|scope| {
        for _ in 0..2 {
            let (counter, gate) = (&counter, &gate);
            scope.spawn(move || {
                if atomic_update {
                    counter.fetch_add(1, Ordering::Relaxed);
                } else {
                    let old = counter.load(Ordering::SeqCst);
                    gate.wait();
                    counter.store(old + 1, Ordering::SeqCst);
                }
            });
        }
    });
    println!("计数 {}", counter.load(Ordering::Relaxed));
    let edge = AtomicUsize::new(usize::MAX);
    let old = edge.fetch_add(1, Ordering::Relaxed);
    println!("旧值为上限 {} 新值 {}", old == usize::MAX, edge.load(Ordering::Relaxed));
}
