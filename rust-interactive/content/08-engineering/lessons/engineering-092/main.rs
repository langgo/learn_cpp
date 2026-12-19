macro_rules! pair {
    ([$($left:expr),*]; [$($right:expr),*]) => {
        vec![$(($left, $right)),*]
    };
}
fn main() {
    let pairs = pair!([1_u16, 2]; ["a", "b"]);
    println!("pairs={pairs:?}");
}
