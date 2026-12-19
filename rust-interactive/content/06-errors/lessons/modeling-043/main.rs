fn main() {
    let mut result: Result<String, String> = Err(String::from("disk"));
    println!("{:?}", result.as_ref());
    match result.as_mut() {
        Ok(value) => value.push_str("!"),
        Err(problem) => problem.push_str("!"),
    }
    println!("{:?}", result);
}
