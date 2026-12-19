use std::collections::BTreeMap;

fn main() {
    let mut m: BTreeMap<i32, &str> =
        [(1, "a"), (2, "b"), (3, "c"), (4, "d")].into_iter().collect();
    let mut right = m.split_off(&3);
    let mid = right.split_off(&4);
    println!(
        "{:?} {:?} {:?}",
        m.keys().collect::<Vec<_>>(),
        mid.keys().collect::<Vec<_>>(),
        right.keys().collect::<Vec<_>>()
    );
}
