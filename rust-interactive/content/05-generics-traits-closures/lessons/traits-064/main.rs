struct Name(String);
impl Name {
    fn bytes(&self) -> usize { self.0.len() }
}
impl AsRef<str> for Name {
    fn as_ref(&self) -> &str { &self.0 }
}
fn read<T: AsRef<str>>(value: &T) -> usize { value.as_ref().len() }
fn main() {
    let name = Name(String::from("Mira"));
    println!("{} {}", name.bytes(), read(&name));
}
