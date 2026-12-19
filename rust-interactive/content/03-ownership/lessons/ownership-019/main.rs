fn main() {
    let mut text = String::from("write");
    let reference = &mut text;
    reference.push_str("!");
    println!("changed={}", reference);
}
