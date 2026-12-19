struct Mark(&'static str);
impl Drop for Mark {
    fn drop(&mut self) { println!("drop {}", self.0); }
}

impl Mark { fn value(&self) -> i32 { 1 } }
fn main() {
    let result = {
        let _local = Mark("local");
        Mark("tail").value()
    };
    println!("result={result}");
}
