use std::collections::HashSet;

fn main() {
    let mut tags = HashSet::new();
    println!("first={}", tags.insert("rust"));
    println!("again={}", tags.insert("rust"));
    println!("replace={:?}", tags.replace("rust"));
    println!("has_rust={}, len={}", tags.contains("rust"), tags.len());
    println!("removed={} again={} has={}", tags.remove("rust"), tags.remove("rust"), tags.contains("rust"));
}
