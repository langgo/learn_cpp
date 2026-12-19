use std::{error::Error, fmt, num::ParseIntError};
#[derive(Debug)]
struct ReadError { input: String, cause: ParseIntError }
impl fmt::Display for ReadError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "invalid input: {}", self.input)
    }
}
impl Error for ReadError {
    fn source(&self) -> Option<&(dyn Error + 'static)> { Some(&self.cause) }
}
fn read(text: &str) -> Result<i32, ReadError> {
    let value = text.parse::<i32>().map_err(|cause| ReadError {
        input: String::from(text), cause,
    })?;
    Ok(value)
}
fn main() {
    let error = read("bad").expect_err("invalid input");
    println!("error={error}; source={}", error.source().is_some());
}
