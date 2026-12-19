fn main() {
    let mut text = String::from("read");
    let reader = &text;
    println!("before={}", reader);
    let writer = &mut text;
    writer.push_str("!");
    println!("after={}", text);
}
