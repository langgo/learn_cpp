#![allow(let_underscore_lock)]
use std::sync::Mutex;

fn main() {
    let mutex = Mutex::new(5);

    let wildcard = {
        let _ = mutex.lock().unwrap();
        mutex.try_lock().is_ok()
    };
    println!("wildcard={wildcard}");

    let named = {
        let _guard = mutex.lock().unwrap();
        mutex.try_lock().is_ok()
    };
    println!("named={named}");

    println!("after={}", *mutex.lock().unwrap());
}
