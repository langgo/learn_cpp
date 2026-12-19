use std::cell::RefCell;
fn main() {
    let value = RefCell::new(5);
    let read = value.borrow();
    println!("second read={}", value.try_borrow().is_ok());
    println!("write conflict={}", value.try_borrow_mut().is_err());
    println!("guard={}", *read);
}
