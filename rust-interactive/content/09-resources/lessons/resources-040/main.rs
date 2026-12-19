use std::cell::Cell;
fn main() {
    let text = Cell::new(String::from("owned"));
    let shared = &text;
    let first = shared.take();
    let second = shared.take();
    println!("first={first:?}; second={second:?}");
}
