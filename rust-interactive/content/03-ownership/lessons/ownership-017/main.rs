fn main() {
    let text = String::from("shared");
    let reference = &text;
    let same = reference;
    println!("reference={} same={} owner={}", reference, same, text);
}
