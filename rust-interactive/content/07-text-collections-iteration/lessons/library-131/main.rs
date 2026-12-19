use std::collections::BTreeMap;
fn main() {
    let mut counts: BTreeMap<String, String> = BTreeMap::new();
    for key in ["rust", "go", "rust"] {
        counts.entry(key.to_string())
            .and_modify(|v| *v = format!("{}x", v))
            .or_insert_with_key(|k| format!("{k}:0"));
    }
    for (k, v) in &counts {
        println!("{k} => {v}");
    }
    let mut placeholder: BTreeMap<String, String> = BTreeMap::new();
    for key in ["go"] {
        placeholder.entry(key.to_string()).or_insert_with(|| format!("{key}:0"));
    }
    println!("placeholder={placeholder:?}");
}
