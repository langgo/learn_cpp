struct Mark(&'static str);
impl Drop for Mark { fn drop(&mut self) { println!("drop {}", self.0); } }
fn main() {
    let _outer = Mark("outer");
    {
        let inner = Mark("inner");
        println!("in block {}", inner.0);
    }
    let old = Mark("old");
    println!("old={}", old.0);
    let old = Mark("new");
    println!("after shadow");
    drop(old);
    println!("end");
}
