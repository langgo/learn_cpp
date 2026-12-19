fn main() {
    let mut records = [(2, "a"), (1, "b"), (2, "c"), (1, "d")];
    records.sort_by_key(|record| record.0);
    println!("sorted={records:?}");

}
