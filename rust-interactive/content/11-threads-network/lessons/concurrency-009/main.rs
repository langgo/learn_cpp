use std::{cell::Cell, thread};
fn require_sync<T: Sync>(value: &T) -> &T { value }
fn main() {
    let value = 9;
    let shared = require_sync(&value);
    thread::scope(|scope| {
        scope.spawn(|| { assert_eq!(*shared, 9); });
    });
    let local = Cell::new(3);
    println!("共享 {value} 本地 {}", local.get());
}
