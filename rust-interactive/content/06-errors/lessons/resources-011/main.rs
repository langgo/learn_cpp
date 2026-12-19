fn triple(value: Result<i32, &str>) -> Result<i32, &str> {
    let number = value?;
    println!("continued");
    Ok(number * 3)
}
fn main() {
    println!("result={:?}", triple(Ok(4)));
}
