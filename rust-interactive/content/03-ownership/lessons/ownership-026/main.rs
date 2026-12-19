fn main() {
    let mut text = String::from("owner");
    let reference = &mut text;
    reference.push_str("!");
    println!("borrowed={}", reference);
    println!("owner={}", text);
}
