fn main() {
    let rows = vec![("a", 1), ("b", 2), ("a", 3), ("a", 4), ("b", 5)];
    let mut adjacent = rows.clone();
    adjacent.dedup_by_key(|row| row.0);
    println!("adjacent={adjacent:?}");
    let mut grouped = rows;
    grouped.sort_by_key(|row| row.0);
    grouped.dedup_by_key(|row| row.0);
    println!("grouped={grouped:?}");
}
