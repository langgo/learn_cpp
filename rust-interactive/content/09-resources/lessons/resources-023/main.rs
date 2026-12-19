struct Mark(&'static str);
impl Drop for Mark {
    fn drop(&mut self) { println!("drop {}", self.0); }
}

struct Pair { first: Mark, second: Mark }
impl Drop for Pair {
    fn drop(&mut self) {
        let _fields = (&self.first, &self.second);
        println!("drop pair");
    }
}
fn main() {
    let _pair = Pair { second: Mark("second"), first: Mark("first") };
    println!("body");
}
