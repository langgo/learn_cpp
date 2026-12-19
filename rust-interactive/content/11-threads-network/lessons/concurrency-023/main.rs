use std::{sync::{Arc, Mutex}, thread};
fn main() {
    let state = Arc::new(Mutex::new(10));
    let shared = Arc::clone(&state);
    let handle = thread::spawn(move || {
        let mut guard = shared.lock().unwrap();
        *guard = -1;
        panic!("更新未完成");
    });
    assert!(handle.join().is_err());
    let mut guard = match state.lock() {
        Ok(guard) => guard,
        Err(error) => error.into_inner(),
    };
    println!("after into_inner: poisoned={} value={}", state.is_poisoned(), *guard);
    *guard = 10;
    println!("repaired: poisoned={} value={}", state.is_poisoned(), *guard);
    state.clear_poison();
    println!("after clear: poisoned={}", state.is_poisoned());
    drop(guard);
    let next = state.lock();
    println!("next lock ok={}", next.is_ok());
}
