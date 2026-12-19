struct Count(u32);
impl From<u16> for Count {
    fn from(value: u16) -> Self { Self(u32::from(value)) }
}
fn consume<T: Into<Count>>(input: T) -> u32 {
    let count: Count = input.into();
    count.0
}
fn main() {
    println!("{}", consume(12_u16));
    println!("{}", consume(Count(9)));
}
