use std::fmt;
#[derive(Debug)]
struct LimitError { limit: i32 }
impl fmt::Display for LimitError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "must be at most {}", self.limit)
    }
}
fn main() {
    let error = LimitError { limit: 10 };
    println!("display={error}");
    println!("debug={error:?}");
}
