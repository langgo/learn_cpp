use std::collections::HashMap;

fn main() {
    let mut prices = HashMap::new();
    println!("first={:?}", prices.insert("tea", 10));
    println!("again={:?}", prices.insert("tea", 12));
    println!("stored={:?}, len={}", prices.get("tea"), prices.len());

}
