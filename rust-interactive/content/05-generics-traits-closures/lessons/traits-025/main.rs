trait Value { fn value(&self) -> u32; }
struct Coin(u32);
impl Value for Coin { fn value(&self) -> u32 { self.0 } }
struct Wrapper<T> { item: T }
impl<T: Value> Wrapper<T> {
    fn doubled(&self) -> u32 { self.item.value() * 2 }
}
fn main() {
    let wrapped = Wrapper { item: Coin(6) };
    let plain = Wrapper { item: false };
    println!("{} {}", wrapped.doubled(), plain.item);
}
