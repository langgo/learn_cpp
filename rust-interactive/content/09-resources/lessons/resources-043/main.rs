use std::cell::RefCell;
fn main() {
    let value = RefCell::new(5);
    let read = value.borrow();
    println!("last read={}", *read);
    println!("before drop={}", value.try_borrow_mut().is_ok());
    drop(read);
    println!("after drop={}", value.try_borrow_mut().is_ok());
}
