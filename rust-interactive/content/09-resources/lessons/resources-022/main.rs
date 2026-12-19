struct Mark(&'static str);
impl Drop for Mark {
    fn drop(&mut self) { println!("drop {}", self.0); }
}

fn main() {
    let _first = Mark("first");
    let _second = Mark("second");
    let _moved = _first;
    println!("body");
}
