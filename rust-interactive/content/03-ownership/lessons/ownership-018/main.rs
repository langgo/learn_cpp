fn main() {
    let mut text = String::from("seed");
    let reference = &text;
    println!("shared={}", reference);
    text.push_str("!");
    println!("owner={}", text);
}
