struct Mark(&'static str);
impl Drop for Mark {
    fn drop(&mut self) { println!("drop {}", self.0); }
}

fn main() {
    let marker = Mark("marker");
    std::mem::forget(marker);
    println!("continued");
}
