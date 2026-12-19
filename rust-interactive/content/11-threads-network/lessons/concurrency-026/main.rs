use std::{sync::{Arc, RwLock}, thread};
fn main() {
    let lock = Arc::new(RwLock::new(7));
    let shared = Arc::clone(&lock);
    let handle = thread::spawn(move || {
        let guard = shared.read().unwrap();
        assert_eq!(*guard, 7);
        panic!("读取失败");
    });
    assert!(handle.join().is_err());
    println!("毒化 {}", lock.is_poisoned());
}
