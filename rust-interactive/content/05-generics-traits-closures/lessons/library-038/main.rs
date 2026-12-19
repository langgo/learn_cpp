fn main() {
    let echo = |value| value;
    let first = echo(3_u32);
    let second = echo(7_u32);
    println!("first={first}, second={second}");
}
