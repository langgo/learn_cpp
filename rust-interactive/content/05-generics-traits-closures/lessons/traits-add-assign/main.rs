struct Weight(u32);
impl std::ops::Add<&Weight> for Weight {
    type Output = Weight;
    fn add(self, rhs: &Weight) -> Weight { Weight(self.0 + rhs.0) }
}
impl std::ops::AddAssign<&Weight> for Weight {
    fn add_assign(&mut self, rhs: &Weight) { self.0 += rhs.0; }
}
fn main() {
    let extra = Weight(3);
    let combined = Weight(10) + &extra;
    let mut pool = Weight(20);
    pool += &extra;
    println!("combined={} pool={} extra={}", combined.0, pool.0, extra.0);
}
