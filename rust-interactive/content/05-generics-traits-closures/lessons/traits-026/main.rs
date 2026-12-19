trait Source {
    type Item;
    fn take(&self) -> Self::Item;
}
struct Counter;
impl Source for Counter {
    type Item = u32;
    fn take(&self) -> u32 { 14 }
}
fn read<S: Source<Item = u32>>(source: &S) -> u32 {
    source.take()
}
fn main() {
    println!("{}", read(&Counter));
}
