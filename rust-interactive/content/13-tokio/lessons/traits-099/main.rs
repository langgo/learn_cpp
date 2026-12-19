use std::{marker::PhantomPinned, pin::Pin};
struct Pinned { value: i32, _pin: PhantomPinned }
fn main() {
    let item = Pinned { value: 1, _pin: PhantomPinned };
    let pinned: Pin<Box<Pinned>> = Box::pin(item);
    let read: &Pinned = pinned.as_ref().get_ref();
    println!("value={}", read.value);
    let mut ordinary = 2;
    *Pin::new(&mut ordinary).get_mut() += 1;
    println!("ordinary={ordinary}");
}
