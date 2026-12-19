use std::{cell::Cell, sync::Mutex};
fn require_sync<T: Sync>() {}
fn main() {
    require_sync::<Mutex<Cell<u32>>>();
    let value = Mutex::new(Cell::new(0));
    std::thread::scope(|scope| {
        for _ in 0..2 {
            scope.spawn(|| { let guard = value.lock().unwrap(); guard.set(guard.get() + 1); });
        }
    });
    println!("value={}", value.lock().unwrap().get());
}
