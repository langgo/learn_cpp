struct Code(u32);
impl std::fmt::Display for Code {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "C{}", self.0)
    }
}
fn main() {
    let text: String = Code(12).to_string();
    println!("{}", text);
}
