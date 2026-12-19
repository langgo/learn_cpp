struct Audit(&'static str);
impl Drop for Audit { fn drop(&mut self) { println!("drop={}", self.0); } }
fn main() {
    let normal = Audit("normal");
    drop(normal);
    let forgotten = Audit("forgotten");
    std::mem::forget(forgotten);
    println!("done");
}
