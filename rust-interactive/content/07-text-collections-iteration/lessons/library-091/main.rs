use std::collections::BTreeMap;

fn main() {
    let mut base = BTreeMap::from([
        (String::from("ink"), 3),
        (String::from("paper"), 5),
    ]);
    let mut patch = BTreeMap::from([
        (String::from("ink"), 8),
        (String::from("pen"), 2),
    ]);
    base.append(&mut patch);
    println!("base={base:?}");
    println!("patch={patch:?}");
}
