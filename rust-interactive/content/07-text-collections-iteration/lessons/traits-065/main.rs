use std::borrow::Borrow;
use std::hash::{Hash, Hasher, DefaultHasher};
fn digest<T: Hash + ?Sized>(value: &T) -> u64 {
    let mut state = DefaultHasher::new();
    value.hash(&mut state);
    state.finish()
}
fn main() {
    let a = String::from("amber");
    let b = String::from("blue");
    let av: &str = Borrow::<str>::borrow(&a);
    let bv: &str = Borrow::<str>::borrow(&b);
    println!("eq_match={}", (a == b) == (av == bv));
    println!("ord_match={}", a.cmp(&b) == av.cmp(bv));
    println!("hash_match={}", digest(&a) == digest(Borrow::<str>::borrow(&a)));
}
