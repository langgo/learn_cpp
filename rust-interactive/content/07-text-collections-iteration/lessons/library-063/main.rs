fn main() {
    let items: [Result<i32, &str>; 3] = [Ok(1), Err("bad"), Ok(3)];
    let result: Result<Vec<i32>, &str> = items.into_iter().map(|item| {
        println!("visit={item:?}");
        item
    }).collect();
    match result {
        Ok(values) => println!("values={values:?}"),
        Err(error) => println!("error={error}"),
    }
}
