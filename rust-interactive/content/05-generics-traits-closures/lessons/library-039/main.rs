fn main() {
    let mut text = String::from("rust");
    text.push_str("!");
    let length = || text.len();
    println!("first={}", length());
    println!("second={}", length());
    println!("owner={text}");
}
