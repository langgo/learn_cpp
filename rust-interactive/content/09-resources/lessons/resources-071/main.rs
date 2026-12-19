use std::rc::Rc;
struct Draft(String);
impl Clone for Draft {
    fn clone(&self) -> Self { println!("clone={}", self.0); Self(self.0.clone()) }
}
fn main() {
    let unique = Rc::new(Draft(String::from("unique")));
    let weak = Rc::downgrade(&unique);
    let owned = Rc::unwrap_or_clone(unique);
    println!("unique={} weak_alive={}", owned.0, weak.upgrade().is_some());
    let shared = Rc::new(Draft(String::from("shared")));
    let other = Rc::clone(&shared);
    let value = Rc::unwrap_or_clone(shared);
    println!("shared={} other={}", value.0, other.0);
}
