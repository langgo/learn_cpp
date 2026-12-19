use std::collections::HashMap;

fn main() {
    let mut counts: HashMap<String, i32> = HashMap::new();
    counts.insert(String::from("rust"), 3);
    let query: &str = "rust";
    match counts.get(query) {
        Some(value) => println!("found={value}"),
        None => println!("missing"),
    }
    println!("len={}", counts.len());

    println!("removed={:?}", counts.remove("rust"));
    println!("removed_again={:?} left={}", counts.remove("rust"), counts.len());
}
