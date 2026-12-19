trait Value { fn value(&self) -> u32; }
struct Token;
impl Value for Token { fn value(&self) -> u32 { 18 } }
fn read<T: Value + ?Sized>(item: &T) -> u32 { item.value() }
fn main() {
    let token = Token;
    let object: &dyn Value = &token;
    println!("{} {}", read(&token), read(object));
}
