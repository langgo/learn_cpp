trait Score { fn score(&self) -> u32; }
impl<T> Score for T {
    fn score(&self) -> u32 { 1 }
}
struct Special;
fn main() {
    println!("{} {}", 7_u32.score(), Special.score());
}
