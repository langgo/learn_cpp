use std::collections::BTreeMap;

fn main() {
    let mut scores = BTreeMap::new();
    scores.insert("z", 2);
    scores.insert("a", 1);
    println!("old={:?}", scores.insert("a", 3));
    for (key, value) in &scores {
        println!("{key}={value}");
    }
    println!("lookup={:?}", scores.get("a"));
    if let Some(value) = scores.get_mut("z") { *value += 1; }
    println!("updated={:?} missing={:?}", scores.get("z"), scores.get("missing"));
}
