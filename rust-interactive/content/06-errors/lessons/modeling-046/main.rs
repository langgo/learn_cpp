fn missing_reason() -> &'static str {
    println!("build error");
    "missing"
}

fn main() {
    let value = Some(6);
    let result: Result<i32, &str> = value.ok_or(missing_reason());
    println!("{:?}", result);
}
