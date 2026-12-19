use std::sync::Arc;
fn main() {
    let mut owner = Arc::new(4);
    let peer = Arc::clone(&owner);
    println!("shared mutable={}", Arc::get_mut(&mut owner).is_some());
    drop(peer);
    if let Some(value) = Arc::get_mut(&mut owner) { *value = 7; }
    println!("value={owner}");
}
