struct Mark(&'static str);
impl Drop for Mark {
    fn drop(&mut self) { println!("drop {}", self.0); }
}

use std::rc::Rc;
fn main() {
    let owner = Rc::new(Mark("value"));
    let weak = Rc::downgrade(&owner);
    println!("before={}", weak.upgrade().is_some());
    drop(owner);
    println!("after={}", weak.upgrade().is_some());

}
