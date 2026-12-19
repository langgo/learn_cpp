use std::{sync::{Arc, Condvar, Mutex}, thread};
fn main() {
    let pair = Arc::new((Mutex::new(false), Condvar::new()));
    let shared = Arc::clone(&pair);
    let handle = thread::spawn(move || {
        let (lock, changed) = &*shared;
        let mut ready = lock.lock().unwrap();
        *ready = true;
        changed.notify_one();
    });
    let (lock, changed) = &*pair;
    let mut ready = lock.lock().unwrap();
    while !*ready {
        ready = changed.wait(ready).unwrap();
    }
    println!("就绪 {}", *ready);
    drop(ready);
    handle.join().unwrap();
}
