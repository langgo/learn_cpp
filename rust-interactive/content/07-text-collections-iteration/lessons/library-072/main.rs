fn main() {
    let mut values = vec![1, 1, 2, 1, 2, 2];
    values.dedup();
    println!("adjacent={values:?}");
    let mut sorted = values.clone();
    sorted.sort();
    sorted.dedup();
    println!("sorted_unique={sorted:?}");
}
