trait Source {
    type Item;
    fn read(&self) -> Self::Item;
}
struct Counter;
impl Source for Counter {
    type Item = u32;
    fn read(&self) -> u32 { 21 }
}
fn main() {
    let counter = Counter;
    let source: &dyn Source<Item = u32> = &counter;
    println!("{}", source.read());
}
