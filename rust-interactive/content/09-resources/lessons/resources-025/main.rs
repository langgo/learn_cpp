struct Record { text: String }
impl Drop for Record {
    fn drop(&mut self) { println!("drop {}", self.text); }
}
fn main() {
    let record = Record { text: String::from("entry") };
    let text = &record.text;
    println!("text={text}");
}
