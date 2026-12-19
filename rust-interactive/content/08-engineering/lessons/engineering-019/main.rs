mod red { pub fn value() -> i32 { 1 } }
mod blue {
    pub fn value() -> i32 { 2 }
    pub fn extra() -> i32 { 3 }
}
use red::value as red_value;
use blue::value as blue_value;
mod child {
    use crate::red::value as red_value;
    pub fn read() -> i32 { red_value() }
}
mod mixed {
    use crate::blue::*;
    use crate::red::value;

    pub fn read() -> (i32, i32) { (value(), extra()) }
}
fn main() {
    println!("{} {} {}", red_value(), blue_value(), child::read());
    println!("mixed={:?}", mixed::read());
}
