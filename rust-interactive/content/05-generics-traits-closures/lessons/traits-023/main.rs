trait Width { fn width(&self) -> u32; }
trait Height { fn height(&self) -> u32; }
struct Panel;
impl Width for Panel { fn width(&self) -> u32 { 5 } }
impl Height for Panel { fn height(&self) -> u32 { 2 } }
fn area<T>(item: &T) -> u32
where
    T: Width + Height,
{
    item.width() * item.height()
}
fn main() {
    println!("{}", area(&Panel));
}
