fn show(value: Option<String>) {
    match value {
        Some(text) => println!("{}", text),
        None => println!("missing"),
    }
}

fn main() {
    show(Some(String::from("note")));
    show(None);
}
