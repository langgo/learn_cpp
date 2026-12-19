trait Text { fn text(&self) -> &str; }
struct Borrowed<'a>(&'a str);
impl Text for Borrowed<'_> {
    fn text(&self) -> &str { self.0 }
}
fn object<'outer, 'data: 'outer>(value: &'outer Borrowed<'data>)
    -> &'outer (dyn Text + 'data) {
    value
}
fn main() {
    let owner = String::from("local");
    let borrowed = Borrowed(&owner);
    println!("{}", object(&borrowed).text());
}
