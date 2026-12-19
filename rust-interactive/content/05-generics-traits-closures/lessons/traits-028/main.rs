trait Width { fn width(&self) -> u32; }
trait Area: Width {
    fn square_area(&self) -> u32 {
        self.width() * self.width()
    }
}
struct Square(u32);
impl Width for Square { fn width(&self) -> u32 { self.0 } }
impl Area for Square {}
fn main() {
    println!("{}", Square(4).square_area());
}
