fn main() {
    let mut text = String::from("aé中");
    text.insert_str(3, "!");
    println!("{text}");
}
