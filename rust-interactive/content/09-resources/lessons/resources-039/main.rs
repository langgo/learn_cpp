use std::cell::Cell;
fn main() {
    let number = Cell::new(3);
    let shared = &number;
    shared.set(7);
    let old = shared.replace(9);
    println!("old={old}; current={}", shared.get());
}
