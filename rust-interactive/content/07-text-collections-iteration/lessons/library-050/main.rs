fn main() {
    let groups = vec![vec![1, 2], vec![], vec![3]];
    let flattened: Vec<i32> = groups.into_iter().flat_map(|group| group).collect();
    println!("flattened={flattened:?}");

    let parsed = [Ok(4), Err("invalid"), Ok(7)];
    let values: Vec<_> = parsed.into_iter().flat_map(|item| item).collect();
    println!("values={values:?}");
}
