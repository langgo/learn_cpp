struct Mark(&'static str);
impl Drop for Mark {
    fn drop(&mut self) { println!("drop {}", self.0); }
}

use std::mem::ManuallyDrop;
fn main() {
    let wrapped = ManuallyDrop::new(Mark("tracked"));
    println!("wrapped={}", wrapped.0);
    let _owned = ManuallyDrop::into_inner(wrapped);
    println!("ordinary owner");
}
