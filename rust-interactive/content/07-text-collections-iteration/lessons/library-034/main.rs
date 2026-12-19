use std::collections::BTreeSet;

fn main() {
    let values = BTreeSet::from([4, 1, 3, 3, 2]);
    println!("ordered={values:?}, len={}", values.len());
    for value in values.range(2..4) {
        println!("in_range={value}");
    }
}
