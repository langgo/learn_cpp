struct Factory<T> {
    create: fn() -> T,
}
impl<T> Clone for Factory<T> {
    fn clone(&self) -> Self { Self { create: self.create } }
}
struct Product(u32);
fn product() -> Product { Product(11) }
fn main() {
    let factory = Factory { create: product };
    let other = factory.clone();
    println!("{} {}", (factory.create)().0, (other.create)().0);

}
