fn require(value: Option<i32>) -> Result<i32, &'static str> {
    let number = value.ok_or_else(|| "missing")?;
    Ok(number + 1)
}
fn maybe(value: Option<i32>) -> Option<i32> {
    Some(value? + 1)
}
fn main() {
    println!("required={:?}", require(None));
    println!("optional={:?}", maybe(None));
}
