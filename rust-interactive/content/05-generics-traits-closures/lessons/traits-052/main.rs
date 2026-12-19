trait Combine<Rhs = Self> {
    fn combine(&self, rhs: &Rhs) -> u32;
}
struct Weight(u32);
impl Combine for Weight {
    fn combine(&self, rhs: &Self) -> u32 { self.0 + rhs.0 }
}
impl Combine<u32> for Weight {
    fn combine(&self, rhs: &u32) -> u32 { self.0 + *rhs }
}
fn main() {
    let weight = Weight(3);
    println!("{}", <Weight as Combine>::combine(&weight, &Weight(4)));
    println!("{}", <Weight as Combine<u32>>::combine(&weight, &8));

}
