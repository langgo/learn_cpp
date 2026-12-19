use std::sync::{RwLock, TryLockError};

fn main() {
    let lock = RwLock::new(3);
    let first = lock.read().unwrap();
    let second = lock.read().unwrap();
    println!("读者 {} {}", *first, *second);
    println!("写者等待 {}", matches!(lock.try_write(), Err(TryLockError::WouldBlock)));
    drop((first, second));
    let mut writer = lock.write().unwrap();
    *writer = 8;
    println!("写后 {}", *writer);

}
