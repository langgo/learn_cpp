fn main() {
    let text = String::from("borrow view");
    let view = text.as_str();
    println!("view={}", view);
    println!("owner={}", text);
}
