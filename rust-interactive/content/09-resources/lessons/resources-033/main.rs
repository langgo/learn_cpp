struct Mark(&'static str);
impl Drop for Mark {
    fn drop(&mut self) { println!("drop {}", self.0); }
}

use std::rc::Rc;
fn main() {
    let first = Rc::new(Mark("shared"));
    let second = Rc::clone(&first);
    println!("same={}; count={}", Rc::ptr_eq(&first, &second), Rc::strong_count(&first));
    drop(first);
    println!("remaining={}", Rc::strong_count(&second));
    drop(second);
    println!("done");
}
