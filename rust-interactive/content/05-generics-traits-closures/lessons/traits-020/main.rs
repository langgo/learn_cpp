trait Tone {
    fn level(&self) -> u32 { 1 }
}
struct Quiet;
struct Loud;
impl Tone for Quiet {}
impl Tone for Loud {
    fn level(&self) -> u32 { 9 }
}
fn main() {
    println!("quiet={}", Quiet.level());
    println!("loud={}", <Loud as Tone>::level(&Loud));
}
