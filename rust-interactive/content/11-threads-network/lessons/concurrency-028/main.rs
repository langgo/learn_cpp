use std::{sync::{Arc, Condvar, Mutex}, thread};
fn main() {
    let pair = Arc::new((Mutex::new(0), Condvar::new()));
    let mut handles = Vec::new();
    for _ in 0..2 {
        let shared = Arc::clone(&pair);
        handles.push(thread::spawn(move || {
            let (lock, changed) = &*shared;
            let guard = lock.lock().unwrap();
            let count = changed.wait_while(guard, |count| *count < 2).unwrap();
            *count
        }));
    }
    let (lock, changed) = &*pair;
    *lock.lock().unwrap() = 2;
    changed.notify_all();
    let mut total = 0;
    let results:Vec<_>=handles.into_iter().map(|handle|handle.join()).collect();
    for result in results{total+=result.expect("worker failed after all joins");}
    println!("观察总和 {total}");
}
