fn main() {
    let nested = vec![Some(1), None, Some(2), None, Some(3)];
    let values: Vec<i32> = nested.into_iter().flatten().collect();
    println!("values={values:?}");
    let results = vec![Ok(1), Err("bad"), Ok(3)];
    let ok_only: Vec<i32> = results.clone().into_iter().flatten().collect();
    println!("ok_only={ok_only:?}");
    let collected: Result<Vec<i32>, &str> = results.into_iter().collect();
    println!("collected={collected:?}");
}
