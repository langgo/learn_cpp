trait Limit {
    const MAX: u32;
}
struct Small;
struct Large;
impl Limit for Small { const MAX: u32 = 3; }
impl Limit for Large { const MAX: u32 = 9; }
fn limit<T: Limit>() -> u32 {
    T::MAX
}
fn main() {
    println!("{} {}", limit::<Small>(), <Large as Limit>::MAX);
}
