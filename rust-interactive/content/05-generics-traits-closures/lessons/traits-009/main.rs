struct Row<const N: usize> {
    values: [u8; N],
}
impl<const N: usize> Row<N> {
    fn width(&self) -> usize {
        self.values.len()
    }
}
fn main() {
    let a = Row { values: [2, 4, 6] };
    let b = Row { values: [8, 9] };
    println!("{} {}", a.width(), b.width());
}
