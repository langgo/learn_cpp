use std::collections::BTreeSet;
fn main() {
    let granted = BTreeSet::from(["read", "write"]);
    let cases = [("all", BTreeSet::from(["read"])), ("partial", BTreeSet::from(["read", "admin"])),
        ("none", BTreeSet::from(["admin"])), ("empty", BTreeSet::new())];
    for (name, required) in cases {
        println!("{name}: subset={} disjoint={}", required.is_subset(&granted), required.is_disjoint(&granted));
    }
}
