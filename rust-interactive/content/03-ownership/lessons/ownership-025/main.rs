fn main() {
    let mut text = String::from("base");
    let first = &mut text;
    first.push_str("1");
    println!("first={}", first);
    let second = &mut text;
    second.push_str("2");
    println!("second={}", second);
}
