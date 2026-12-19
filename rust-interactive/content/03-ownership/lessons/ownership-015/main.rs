fn show(text: &String) {
    println!("borrowed={}", text);
}

fn main() {
    let text = String::from("borrowed");
    show(&text);
    println!("owner={}", text);
}
