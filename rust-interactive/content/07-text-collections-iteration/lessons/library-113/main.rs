fn main() {
    let mut allowed = 2..=4;
    let saved = allowed.clone();
    let seen: Vec<_> = allowed.by_ref().collect();
    let late = allowed.clone();
    println!("seen={seen:?}");
    println!("original:empty={},contains3={}", allowed.is_empty(), allowed.contains(&3));
    println!("before:empty={},contains3={}", saved.is_empty(), saved.contains(&3));
    println!("after:empty={},contains3={}", late.is_empty(), late.contains(&3));
}
