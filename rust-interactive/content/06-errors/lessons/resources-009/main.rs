fn main() {
    let optional: Option<Result<i32, &str>> = Some(Err("invalid"));
    let result = optional.transpose();
    println!("result={result:?}");
    let absent: Option<Result<i32, &str>> = None;
    println!("absent={:?}", absent.transpose());
}
