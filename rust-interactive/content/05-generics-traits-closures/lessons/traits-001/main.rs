fn first<T>(left: T, _right: T) -> T {
    left
}
fn main() {
    let chosen = first(12_u32, 30_u32);
    println!("chosen={chosen}");
}
