use std::future::Future;
trait Source {
    fn fetch(&self) -> impl Future<Output = u16> + Send;
}
struct Fixed(u16);
impl Source for Fixed {
    async fn fetch(&self) -> u16 {
        println!("future body");
        self.0
    }
}
fn require_send<T: Send>(_: T) {}
fn concrete(source: &Fixed) { require_send(source.fetch()); }
fn generic<S: Source>(source: &S) { require_send(source.fetch()); }
fn main() {
    let source = Fixed(7);
    concrete(&source);
    generic(&source);
    println!("type_checked=true");
}
