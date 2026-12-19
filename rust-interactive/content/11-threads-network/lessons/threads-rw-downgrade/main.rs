use std::{sync::{RwLock,RwLockWriteGuard,TryLockError},thread};
fn main(){
    let lock=RwLock::new(3);let mut writer=lock.write().unwrap();*writer=8;
    let snapshot = RwLockWriteGuard::downgrade(writer);
    let (observed, blocked) = thread::scope(|scope| {
        scope.spawn(|| {
            let observed = *lock.try_read().unwrap();
            let blocked = matches!(lock.try_write(), Err(TryLockError::WouldBlock));
            (observed, blocked)
        }).join().unwrap()
    });
    println!("交付 {} 观察 {observed} 写者等待 {blocked}", *snapshot);
    drop(snapshot);
    println!("交付后可写 {}", lock.try_write().is_ok());
}
