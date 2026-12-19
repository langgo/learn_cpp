use std::hash::{Hash, Hasher, DefaultHasher};
struct Key {
    id: u32,
    note: &'static str,
}
impl PartialEq for Key {
    fn eq(&self, other: &Self) -> bool { self.id == other.id }
}
impl Eq for Key {}
impl Hash for Key {
    fn hash<H: Hasher>(&self, state: &mut H) { self.id.hash(state); }
}
fn digest<T: Hash>(value: &T) -> u64 {
    let mut state = DefaultHasher::new();
    value.hash(&mut state);
    state.finish()
}
fn main() {
    let a = Key { id: 3, note: "left" };
    let b = Key { id: 3, note: "right" };
    println!("{} {}", a.note, b.note);
    println!("equal={}, same_hash={}", a == b, digest(&a) == digest(&b));
}
