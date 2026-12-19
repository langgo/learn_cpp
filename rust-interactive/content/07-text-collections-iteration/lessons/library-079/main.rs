fn main() {
    let mut records = [(2, "z"), (1, "b"), (2, "a")];
    records.sort_by(|left, right| {
        left.0.cmp(&right.0).then(left.1.cmp(right.1))
    });
    println!("sorted={records:?}");
    println!("primary={:?}", 1.cmp(&2));
    println!("reverse={:?}", 1.cmp(&2).reverse());
}
