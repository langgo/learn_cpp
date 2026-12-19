struct View<'a, T> {
    value: &'a T,
}
fn main() {
    let number = 31_u32;
    let view = View { value: &number };
    println!("{}", view.value);
}
