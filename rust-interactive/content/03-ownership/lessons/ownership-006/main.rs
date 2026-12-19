fn consume(text: String) {
    println!("received={}", text);
}

fn main() {
    let text = String::from("ticket");
    consume(text);
    println!("caller finished");
}
