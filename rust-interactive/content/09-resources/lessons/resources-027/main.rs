struct Mark(&'static str);
impl Drop for Mark {
    fn drop(&mut self) { println!("drop {}", self.0); }
}

fn work(failed: bool) {
    let _outer = Mark("outer");
    {
        let _inner = Mark("inner");
        if failed { panic!("work failed"); }
        println!("success");
    }
}
fn main() { work(false); }
