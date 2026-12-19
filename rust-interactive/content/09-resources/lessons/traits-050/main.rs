struct Guard(&'static str);
impl Drop for Guard {
    fn drop(&mut self) { println!("drop={}", self.0); }
}
fn main() {
    {
        let guard = Guard("inner");
        println!("using={}", guard.0);
    }
    println!("after block");
}
