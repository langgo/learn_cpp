use std::collections::HashMap;

fn main() {
    let mut scores = HashMap::new();
    scores.insert("z", 2);
    scores.insert("a", 1);
    let mut keys: Vec<&str> = Vec::new();
    for key in scores.keys() {
        keys.push(*key);
    }
    keys.sort();
    for key in keys {
        println!("{key}={}", scores[key]);
    }
}
