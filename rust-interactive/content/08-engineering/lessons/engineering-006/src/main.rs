#![warn(clippy::needless_bool)]
fn positive(value: i32) -> bool {
    if value > 0 { true } else { false }
}
fn main() { println!("{}", positive(3)); }
