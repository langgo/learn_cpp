use std::{error::Error, fmt, num::ParseIntError};
#[derive(Debug)]
struct ReadError { cause: ParseIntError }
impl fmt::Display for ReadError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "cannot read integer")
    }
}
impl Error for ReadError {
    fn source(&self) -> Option<&(dyn Error + 'static)> { Some(&self.cause) }
}
fn main() {
    let cause = "bad".parse::<i32>().expect_err("input is not an integer");
    let error = ReadError { cause };
    println!("outer={error}");
    println!("has source={}", error.source().is_some());
    let parse_source = error.source().is_some_and(|cause| cause.is::<ParseIntError>());
    println!("parse source={parse_source}");
}
