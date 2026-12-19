struct Boxed<T> {
    value: T,
}
impl<T> Boxed<T> {
    fn join<U>(self, other: U) -> (T, U) {
        (self.value, other)
    }
}
fn main() {
    let item = Boxed { value: 9_u32 };
    let (number, state) = item.join(true);
    println!("{number} {state}");
}
