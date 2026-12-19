trait Label {
    fn name(&self) -> &str;
    fn length(&self) -> usize {
        self.name().len()
    }
}
struct File;
impl Label for File {
    fn name(&self) -> &str { "readme" }
}
fn main() {
    println!("{}", File.length());
}
