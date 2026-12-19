struct User {
    id: u32,
    label: &'static str,
}
impl PartialEq for User {
    fn eq(&self, other: &Self) -> bool {
        self.id == other.id
    }
}
fn main() {
    let a = User { id: 7, label: "old" };
    let b = User { id: 7, label: "new" };
    println!("{} -> {}", a.label, b.label);
    println!("equal={}, unequal={}", a == b, a != b);
}
