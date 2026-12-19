trait Width { fn width(&self) -> u32; }
trait Height { fn height(&self) -> u32; }
struct Rect;
impl Width for Rect { fn width(&self) -> u32 { 3 } }
impl Height for Rect { fn height(&self) -> u32 { 4 } }
fn area<T: Width + Height>(item: &T) -> u32 {
    item.width() * item.height()
}
fn main() {
    println!("{}", area(&Rect));
}
