fn main() {
    let mut rows = vec![("a", 1), ("a", 2), ("b", 4), ("a", 8)];
    rows.dedup_by(|later, earlier| {
        if later.0 == earlier.0 {
            earlier.1 += later.1;
            true
        } else {
            false
        }
    });
    println!("rows={rows:?}");
}
