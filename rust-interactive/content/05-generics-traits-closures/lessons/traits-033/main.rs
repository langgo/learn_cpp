struct Pixel(u8);
impl Clone for Pixel {
    fn clone(&self) -> Self { *self }
}
impl Copy for Pixel {}
fn main() {
    let first = Pixel(8);
    let copied = first;
    let cloned = first.clone();
    println!("{} {} {}", first.0, copied.0, cloned.0);
}
