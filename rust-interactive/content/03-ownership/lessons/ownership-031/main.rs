fn append(text: &mut String) {
    text.push_str("!");
}

fn main() {
    let mut text = String::from("call");
    let reference = &mut text;
    append(reference);
    reference.push_str("?");
    println!("reference={}", reference);
}
