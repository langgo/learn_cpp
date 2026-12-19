trait Value { fn value(&self) -> u32; }
struct First(u32);
struct Second(u32);
impl Value for First { fn value(&self) -> u32 { self.0 } }
impl Value for Second { fn value(&self) -> u32 { self.0 } }
fn choose(flag: bool) -> impl Value {
    if flag { First(10) } else { First(20) }
}
fn main() {
    println!("{} {}", choose(false).value(), Second(30).value());
}
