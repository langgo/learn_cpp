use std::{cell::RefCell, rc::Rc};
fn main() {
    let first = Rc::new(RefCell::new(3));
    let second = Rc::clone(&first);
    *second.borrow_mut() = 8;
    let read = first.borrow();
    println!("seen={}; owners={}", *read, Rc::strong_count(&first));
    println!("write conflict={}", second.try_borrow_mut().is_err());
}
