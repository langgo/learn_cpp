struct Rank(u32);
impl PartialEq for Rank {
    fn eq(&self, other: &Self) -> bool { self.0 == other.0 }
}
impl Eq for Rank {}
impl PartialOrd for Rank {
    fn partial_cmp(&self, other: &Self) -> Option<std::cmp::Ordering> {
        Some(self.cmp(other))
    }
}
impl Ord for Rank {
    fn cmp(&self, other: &Self) -> std::cmp::Ordering {
        self.0.cmp(&other.0)
    }
}
fn main() {
    let a = Rank(2);
    let b = Rank(5);
    println!("cmp={:?}, partial={:?}, equal={}", a.cmp(&b), a.partial_cmp(&b), a == b);
}
