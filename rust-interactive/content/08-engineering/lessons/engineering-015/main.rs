mod left { pub fn value() -> i32 { 2 } }
mod right { pub fn value() -> i32 { 9 } }
fn main() { let _ = left::value(); println!("{} {}", left::value(), right::value()); }
