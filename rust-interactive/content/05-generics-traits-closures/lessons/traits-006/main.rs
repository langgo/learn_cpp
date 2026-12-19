struct Wrapper<T> {
    value: T,
}
impl<T> Wrapper<T> {
    fn get(&self) -> &T {
        &self.value
    }
}
fn main() {
    let item = Wrapper { value: 17_u32 };
    println!("{}", item.get());
}
