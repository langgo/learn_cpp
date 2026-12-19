fn show(text: &str) {
    println!("text={}", text);
}

fn main() {
    let owned = String::from("owned");
    show("literal");
    show(&owned);
    println!("owner={}", owned);
}
