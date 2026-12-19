fn main() {
    let first: Option<i32> = Some(4);
    println!("{}", first.unwrap());
    let second = Some(String::from("ready"));
    println!("{}", second.expect("second value must exist"));
}
