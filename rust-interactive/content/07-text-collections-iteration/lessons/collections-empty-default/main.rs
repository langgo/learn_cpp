struct Product;
struct Queue<T> { items: Vec<T> }
impl<T> Default for Queue<T> {
    fn default() -> Self { Self { items: Vec::new() } }
}
fn main() {
    let queue: Queue<Product> = Default::default();
    println!("queue={}", queue.items.len());
}
