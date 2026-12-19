fn view(text: &String) -> &String { text }
fn main() {
    let text = String::from("rust");
    let borrowed = view(&text);
    println!("view={borrowed} owner={text}");
}
