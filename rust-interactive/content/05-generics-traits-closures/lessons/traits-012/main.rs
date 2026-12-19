fn borrow<'a, T>(value: &'a T) -> &'a T {
    value
}
fn main() {
    let number = 25_u32;
    let view = borrow(&number);
    println!("{}", view);
}
