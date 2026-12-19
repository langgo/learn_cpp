struct Title(String);
impl std::ops::Deref for Title {
    type Target = str;
    fn deref(&self) -> &str { &self.0 }
}
fn display<T: std::fmt::Display>(value: &T) -> String {
    value.to_string()
}
fn read(value: &str) -> usize { value.len() }
fn main() {
    let title = Title(String::from("rust"));
    println!("len={}, method={}", read(&title), title.len());
    println!("{}", display(&title.0));
}
