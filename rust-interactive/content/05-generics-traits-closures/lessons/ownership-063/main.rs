fn extend(text: &mut String) -> &mut String {
    text.push_str("!");
    text
}

fn main() {
    let mut text = String::from("return");
    let returned = extend(&mut text);
    returned.push_str("?");
    println!("returned={}", returned);
    println!("owner={}", text);
}
