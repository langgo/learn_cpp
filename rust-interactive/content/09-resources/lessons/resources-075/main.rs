use std::cell::{Ref, RefCell};
fn main() {
    let slot = RefCell::new(Some(String::from("ready")));
    let projected = Ref::filter_map(slot.borrow(), |value| value.as_ref());
    println!("projected={}", projected.is_ok());
    println!("before_drop={}", slot.try_borrow_mut().is_ok());
    drop(projected);
    println!("after_drop={}", slot.try_borrow_mut().is_ok());
}
