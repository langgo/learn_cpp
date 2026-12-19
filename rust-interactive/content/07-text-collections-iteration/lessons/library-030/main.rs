use std::collections::BTreeMap;
use std::ops::Bound::{Excluded, Included};

fn main() {
    let mut values = BTreeMap::new();
    for key in [1, 2, 3, 4] {
        values.insert(key, key * 10);
    }
    for (key, value) in values.range((Included(2), Excluded(4))) {
        println!("{key}={value}");
    }

}
