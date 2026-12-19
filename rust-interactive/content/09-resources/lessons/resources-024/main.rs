struct Mark(&'static str);
impl Drop for Mark {
    fn drop(&mut self) { println!("drop {}", self.0); }
}

fn main() {
    let value = Mark("owned");
    let _ = value;
    println!("before");
    std::mem::drop(value);
    println!("after");
}
