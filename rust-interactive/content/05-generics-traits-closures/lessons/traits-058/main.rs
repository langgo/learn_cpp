trait Build {
    fn size(&self) -> u32;
    fn new() -> Self where Self: Sized;
}
struct Panel(u32);
impl Build for Panel {
    fn size(&self) -> u32 { self.0 }
    fn new() -> Self { Self(6) }
}
fn main() {
    let panel = Panel::new();
    let view: &dyn Build = &panel;
    println!("{}", view.size());
}
