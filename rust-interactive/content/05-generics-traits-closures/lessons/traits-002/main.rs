fn pair<T, U>(left: T, right: U) -> (T, U) {
    (left, right)
}
fn main() {
    let (count, enabled) = pair(4_u32, true);
    println!("count={count}, enabled={enabled}");
}
