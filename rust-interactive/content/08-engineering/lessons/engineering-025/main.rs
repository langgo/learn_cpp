macro_rules! list {
    ($($value:expr),*) => { vec![$($value),*] };
}
fn main() {
    let empty: Vec<i32> = list!();
    println!("{:?} {:?}", empty, list!(2, 4));
}
