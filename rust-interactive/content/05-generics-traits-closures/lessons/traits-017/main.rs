trait Count {
    fn count(&self) -> u32;
}
struct Basket(u32);
impl Count for Basket {
    fn count(&self) -> u32 {
        self.0
    }
}
fn main() {
    let basket = Basket(5);
    println!("{}", basket.count());
}
