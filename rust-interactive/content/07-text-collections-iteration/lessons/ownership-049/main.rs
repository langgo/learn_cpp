fn main() {
    let mut text = String::from("tea cup");
    let word = &text[..3];
    println!("word={}", word);
    text.push_str("!");
    println!("owner={}", text);
}
