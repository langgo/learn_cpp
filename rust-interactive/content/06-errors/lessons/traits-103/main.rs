struct Port(u16);
fn main() {
    let original = Port(8080);
    let same: Port = Port::from(original);
    println!("same={}", same.0);
}
