use std::{panic::{catch_unwind, AssertUnwindSafe}, sync::Mutex};
fn probe(inside: bool) {
    let mutex = Mutex::new(0);
    let updated = 7;
    let caught = if inside {
        catch_unwind(AssertUnwindSafe(|| {
            let mut guard = mutex.lock().unwrap();
            *guard = updated;
            panic!("inside");
        }))
    } else {
        let mut guard = mutex.lock().unwrap();
        let result = catch_unwind(AssertUnwindSafe(|| {
            *guard = updated;
            panic!("outside");
        }));
        drop(guard);
        result
    };
    println!("inside={inside} caught={} poisoned={}", caught.is_err(), mutex.is_poisoned());
    let guard = mutex.lock().unwrap_or_else(|error| error.into_inner());
    println!("value={}", *guard);
}
fn main() { probe(false); probe(true); }
