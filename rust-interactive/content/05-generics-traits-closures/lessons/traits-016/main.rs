struct Label<'a> {
    saved: &'a str,
}
impl<'a> Label<'a> {
    fn saved(&self) -> &'a str {
        self.saved
    }
    fn incoming<'b>(&self, text: &'b str) -> &'b str {
        text
    }
}
fn main() {
    let label = Label { saved: "stored" };
    let local = String::from("fresh");
    println!("{} {}", label.saved(), label.incoming(&local));
}
