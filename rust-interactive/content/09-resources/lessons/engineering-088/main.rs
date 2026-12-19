use std::cell::Cell;
use std::ops::AddAssign;
fn next(label: &str, counter: &Cell<u32>) -> u32 {
    let value = counter.get() + 1;
    counter.set(value);
    println!("{label}={value}");
    value
}
fn primitive(counter: &Cell<u32>) {
    let mut value = 10_u32;
    *{ next("left", counter); &mut value } += next("right", counter);
    println!("primitive={value}");
}
fn generic<T: AddAssign<u32>>(value: &mut T, counter: &Cell<u32>) {
    *{ next("left", counter); value } += next("right", counter);
}
fn main() {
    let counter = Cell::new(0);
    primitive(&counter);
    counter.set(0);
    let mut value = 10_u32;
    let _ = generic::<u32> as fn(&mut u32, &Cell<u32>);
    generic(&mut value, &counter);
    println!("generic={value}");
}
