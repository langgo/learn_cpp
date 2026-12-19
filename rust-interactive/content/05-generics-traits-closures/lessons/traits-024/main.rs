trait Value { fn value(&self) -> u32; }
trait Twice { fn twice(&self) -> u32; }
impl<T: Value> Twice for T {
    fn twice(&self) -> u32 { self.value() * 2 }
}
struct Coin(u32);
struct Chip(u32);
impl Value for Coin { fn value(&self) -> u32 { self.0 } }
impl Value for Chip { fn value(&self) -> u32 { self.0 } }
fn main() {
    println!("{} {}", Coin(3).twice(), Chip(7).twice());
}
