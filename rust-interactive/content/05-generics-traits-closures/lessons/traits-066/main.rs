trait Amount { fn amount(&self) -> usize; }
impl Amount for usize { fn amount(&self) -> usize { *self } }
fn snapshot<'a>(text: &'a String) -> impl Amount + use<> {
    text.len()
}
fn main() {
    let mut text = String::from("cat");
    let saved = snapshot(&text);
    text.push_str("s");
    println!("saved={}, now={}", saved.amount(), text.len());
}
