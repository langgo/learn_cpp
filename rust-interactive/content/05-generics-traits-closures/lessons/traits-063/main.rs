struct UserId(u64);
impl std::fmt::Display for UserId {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "user:{}", self.0)
    }
}
fn lookup(id: UserId) -> u64 { id.0 }
fn main() {
    let id = UserId(42);
    println!("{}", id);
    println!("raw={}", lookup(id));
}
