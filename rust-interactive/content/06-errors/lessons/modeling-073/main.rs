fn main() {
    let mut slot: Option<String> = Some(String::from("a"));
    let first = slot.insert(String::from("b"));
    first.push_str("!");
    println!("first={first}");
    println!("slot={slot:?}");
    let mut cache: Option<String> = Some(String::from("keep"));
    let kept = cache.get_or_insert_with(|| String::from("default"));
    kept.push_str("!");
    println!("cache={cache:?}");
}
