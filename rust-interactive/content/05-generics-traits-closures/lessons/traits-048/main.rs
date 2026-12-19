struct Document {
    title: String,
}
impl AsRef<str> for Document {
    fn as_ref(&self) -> &str { &self.title }
}
fn bytes<T: AsRef<str>>(value: &T) -> usize {
    value.as_ref().len()
}
fn main() {
    let document = Document { title: String::from("report") };
    println!("{} {}", bytes(&document), document.title);
    println!("owned={} borrowed={}", bytes(&String::from("rust")), bytes(&"go"));
    let title = String::from("title");
    println!("shared={} title={title}", bytes(&&title));
}
