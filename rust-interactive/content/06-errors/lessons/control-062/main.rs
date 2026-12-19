fn outer(input: &str) -> i32 {
    let parse = || -> Result<i32, String> { Ok(input.parse::<i32>().map_err(|e| e.to_string())?) };
    let value = parse();
    println!("value={value:?}");
    value.unwrap_or(0) + 1
}
fn main() {
    println!("outer={}", outer("bad"));
    println!("outer={}", outer("4"));
}
