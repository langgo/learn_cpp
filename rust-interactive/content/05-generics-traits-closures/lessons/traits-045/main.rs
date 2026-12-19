struct Width(u32);
impl From<u16> for Width {
    fn from(value: u16) -> Self {
        Self(u32::from(value))
    }
}
fn main() {
    let width = Width::from(500_u16);
    println!("{}", width.0);
}
