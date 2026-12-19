use std::sync::{Mutex, TryLockError};

fn main() {
    let mut m = Mutex::new(vec![1, 2]);
    {
        let v = m.get_mut().unwrap();
        v.push(3);
    }
    println!("after get_mut = {:?}", *m.lock().unwrap());

    let g = m.lock().unwrap();
    match m.try_lock() {
        Ok(_) => println!("try_lock while held = ok"),
        Err(TryLockError::WouldBlock) => println!("try_lock while held = would_block"),
        Err(TryLockError::Poisoned(_)) => println!("try_lock while held = poisoned"),
    }
    drop(g);
    println!("try_lock after drop = {:?}", m.try_lock().map(|g| g.len()));
}
