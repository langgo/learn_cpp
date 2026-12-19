use std::collections::HashMap;
fn main() {
    let mut counts = HashMap::from([(String::from("rust"), 3), (String::from("go"), 8)]);
    if let [Some(rust), Some(go)] = counts.get_disjoint_mut(["rust", "go"]) {
        std::mem::swap(rust, go);
    }
    println!("rust={} go={}", counts["rust"], counts["go"]);
    let [_, missing] = counts.get_disjoint_mut(["rust", "missing"]);
    println!("unmatched={}", missing.is_none());
}
