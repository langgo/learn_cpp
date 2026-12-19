fn difference(left: i32, right: i32) -> i32 { left - right }
fn from_zero(right: i32) -> i32 { difference(0, right) }
fn main() { println!("from_zero={}", from_zero(4)); }
