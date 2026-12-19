enum Empty<T> { Missing, Present(T) }
fn empty<T>() -> Empty<T> { Empty::Missing }
fn missing<T>(item: Empty<T>) -> bool { match item { Empty::Missing => true, Empty::Present(_) => false } }
fn main() {
    let value: Empty<u32> = empty();
    let other = empty::<bool>();
    println!("first={}, second={}", missing(value), missing(other));
    println!("present={}", missing(Empty::Present(7)));
}
