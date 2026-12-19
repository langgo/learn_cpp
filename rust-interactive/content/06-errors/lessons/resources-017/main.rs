use std::num::ParseIntError;
#[derive(Debug)]
struct ReadError(ParseIntError);
impl From<ParseIntError> for ReadError {
    fn from(error: ParseIntError) -> Self { Self(error) }
}
fn read(text: &str) -> Result<i32, ReadError> {
    let value = text.parse::<i32>()?;
    Ok(value)
}
fn main() {
    match read("bad") {
        Ok(value) => println!("value={value}"),
        Err(error) => println!("kind={:?}", error.0.kind()),
    }
}
