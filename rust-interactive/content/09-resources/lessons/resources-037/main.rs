struct Mark(&'static str);
impl Drop for Mark {
    fn drop(&mut self) { println!("drop {}", self.0); }
}

use std::sync::Arc;
fn main() {
    let first = Arc::new(Mark("atomic"));
    let second = Arc::clone(&first);
    println!("same={}; count={}", Arc::ptr_eq(&first, &second), Arc::strong_count(&first));
    drop(first);
    println!("remaining={}", Arc::strong_count(&second));
    drop(second);

}
