use std::ops::Neg;
#[derive(Debug, PartialEq)]
struct Offset(i32);
impl Neg for Offset {
    type Output = Offset;
    fn neg(self) -> Self::Output { Offset(-self.0) }
}
fn main() {
    let value = Offset(7);
    println!("{:?}", -value);
}
