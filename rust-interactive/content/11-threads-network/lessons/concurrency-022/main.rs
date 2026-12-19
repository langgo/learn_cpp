use std::sync::{Mutex, TryLockError};
fn main() {
    let lock = Mutex::new(3);
    let guard = lock.lock().unwrap();
    println!("读取 {}", *guard);
    let release = true;
    if release { drop(guard); }
    match lock.try_lock() {
        Ok(value) => println!("已取得 {}", *value),
        Err(TryLockError::WouldBlock) => println!("仍持锁"),
        Err(TryLockError::Poisoned(_)) => panic!("本例没有panic"),
    }

}
