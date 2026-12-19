use std::rc::Rc;
fn main() {
    let mut owner = Rc::new(5);
    let weak = Rc::downgrade(&owner);
    println!("with weak={}", Rc::get_mut(&mut owner).is_some());
    drop(weak);
    if let Some(value) = Rc::get_mut(&mut owner) { *value = 9; }
    println!("value={owner}");

}
