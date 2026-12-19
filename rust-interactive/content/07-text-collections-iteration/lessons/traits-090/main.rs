struct Countdown(u32);
impl Iterator for Countdown {
    type Item = u32;
    fn next(&mut self) -> Option<u32> {
        if self.0 == 0 { None } else { let v = self.0 - 1; self.0 = v; Some(v) }
    }
}
struct Bag(Vec<i32>);
impl<'a> IntoIterator for &'a Bag {
    type Item = &'a i32;
    type IntoIter = std::slice::Iter<'a, i32>;
    fn into_iter(self) -> Self::IntoIter { self.0.iter() }
}
fn main() {
    println!("sum={}", Countdown(4).sum::<u32>());
    let bag = Bag(vec![1, 2]);
    let total: i32 = (&bag).into_iter().sum();
    println!("total={total} len={}", bag.0.len());
}
