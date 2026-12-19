struct Label { text: String }
impl Label {
    fn read(&self) -> &String { &self.text }
}
fn main() {
    let mut label = Label { text: String::from("stored") };
    let view = label.read();
    println!("{view}");
    label.text.push_str("!");
}
