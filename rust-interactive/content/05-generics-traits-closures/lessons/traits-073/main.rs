struct Id(u16);
impl From<u16> for Id {
    fn from(value: u16) -> Self { Self(value) }
}
fn main() {
    let id = Id::from(7_u16);
    println!("id={}", id.0);
}
