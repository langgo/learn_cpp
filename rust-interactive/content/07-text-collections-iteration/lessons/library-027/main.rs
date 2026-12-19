use std::collections::HashMap;

fn main() {
    let mut counts = HashMap::new();
    counts.insert("rust", 2);
    let count = counts.entry("rust").or_insert(10);
    *count += 1;
    println!("entry_value={count}");
    println!("stored={:?}, len={}", counts.get("rust"), counts.len());

    let mut values = HashMap::from([("tea", 7)]);
    let mut loads = 0;
    for key in ["tea", "water", "water"] {
        values.entry(key).or_insert_with(|| {
            loads += 1;
            5
        });
    }
    println!("loads={loads}; tea={} water={}", values["tea"], values["water"]);
}
