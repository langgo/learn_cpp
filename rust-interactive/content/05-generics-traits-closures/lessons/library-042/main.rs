fn main() {
    let text = String::from("owned");
    let length = move || text.len();
    println!("first={}", length());
    println!("second={}", length());
}
