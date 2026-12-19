trait Counter {
    fn read(&self) -> u32;
    fn bump(&mut self);
    fn finish(self) -> u32;
}
struct Total(u32);
impl Counter for Total {
    fn read(&self) -> u32 { self.0 }
    fn bump(&mut self) { self.0 += 1; }
    fn finish(self) -> u32 { self.0 }
}
fn main() {
    let mut total = Total(2);
    total.bump();
    println!("read={}", total.read());
    println!("finish={}", total.finish());
}
