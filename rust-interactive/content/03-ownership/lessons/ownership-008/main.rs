fn pass(text: String) -> String {
    text
}

fn main() {
    let text = String::from("parcel");
    let returned = pass(text);
    println!("returned={}", returned);
}
