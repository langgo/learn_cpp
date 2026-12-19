fn main() {
    let mut text = String::from("mutable");
    let first = &mut text;
    let second = first;
    second.push_str("!");
    println!("second={}", second);
}
