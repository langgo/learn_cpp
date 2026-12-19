trait Value { fn value(&self) -> u32; }
struct Apple;
struct Orange;
impl Value for Apple { fn value(&self) -> u32 { 2 } }
impl Value for Orange { fn value(&self) -> u32 { 5 } }
fn total(left: impl Value, right: impl Value) -> u32 {
    left.value() + right.value()
}
fn main() {
    println!("{}", total(Apple, Orange));
}
