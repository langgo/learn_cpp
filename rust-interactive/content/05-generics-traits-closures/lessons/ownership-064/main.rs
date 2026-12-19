fn main() {
    let reference = &String::from("held");
    println!("first={}", reference);
    println!("between reads");
    println!("again={}", reference);
}
