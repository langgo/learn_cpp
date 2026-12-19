trait Echo {
    fn echo<'a>(&self, text: &'a str) -> &'a str;
}
struct Plain;
impl Echo for Plain {
    fn echo<'a>(&self, text: &'a str) -> &'a str { text }
}
fn main() {
    let plain = Plain;
    let echo: &dyn Echo = &plain;
    println!("{}", echo.echo("hello"));
}
