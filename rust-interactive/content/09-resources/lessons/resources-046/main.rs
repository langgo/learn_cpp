#[derive(Debug)]
struct Setting(i32);
impl Default for Setting {
    fn default() -> Self { Self(7) }
}
fn main() {
    let mut current = Setting(20);
    let old = std::mem::take(&mut current);
    println!("old={}; current={}", old.0, current.0);
}
