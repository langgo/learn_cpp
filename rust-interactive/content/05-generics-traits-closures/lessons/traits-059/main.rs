trait Value { fn value(&self) -> u32; }
struct Coin;
struct Stamp;
impl Value for Coin { fn value(&self) -> u32 { 3 } }
impl Value for Stamp { fn value(&self) -> u32 { 7 } }
fn fixed<T: Value>(item: &T) -> u32 { item.value() }
fn main() {
    let coin = Coin;
    let stamp = Stamp;
    let items: [&dyn Value; 2] = [&coin, &stamp];
    println!("fixed={}", fixed(&coin));
    println!("dynamic={} {}", items[0].value(), items[1].value());
}
