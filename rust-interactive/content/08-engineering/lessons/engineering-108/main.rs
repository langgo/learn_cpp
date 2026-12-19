fn answer() -> i32 { 42 }
macro_rules! answer { () => { 41 }; }
struct Probe;
impl Probe {
    fn answer(&self) -> i32 { 40 }
}
fn main() {
    println!("{}", answer!() + answer() + Probe.answer());
}
