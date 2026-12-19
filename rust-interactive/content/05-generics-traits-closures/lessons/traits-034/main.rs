#[derive(Clone, Copy)]
struct Link<'a> {
    text: &'a String,
}
struct Owned {
    text: String,
}
fn main() {
    let owner = String::from("source");
    let a = Link { text: &owner };
    let b = a;
    let owned = Owned { text: String::from("owned") };
    println!("{} {}", a.text, b.text);
    println!("{}", owned.text);
}
