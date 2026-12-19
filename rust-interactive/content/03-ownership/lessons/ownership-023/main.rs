fn main() {
    let mut text = String::from("many");
    let first = &text;
    let second = &text;
    println!("first={} second={}", first, second);
    text.push_str("!");
    println!("owner={}", text);
}
