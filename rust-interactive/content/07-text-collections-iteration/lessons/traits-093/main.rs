#[derive(Debug, PartialEq)]
struct Meter(u32);
#[derive(Debug, PartialEq)]
struct Centimeter(u32);
impl PartialEq<Centimeter> for Meter {
    fn eq(&self, other: &Centimeter) -> bool { u64::from(self.0) * 100 == u64::from(other.0) }
}
impl PartialEq<Meter> for Centimeter {
    fn eq(&self, other: &Meter) -> bool { other == self }
}
fn main() {
    let m = Meter(1);
    let c = Centimeter(100);
    println!("m_eq_c={} c_eq_m={}", m == c, c == m);
    let list = vec![Meter(1), Meter(2)];
    println!("has={}", list.contains(&m));
}
