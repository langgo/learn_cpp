use std::num::ParseIntError;
#[derive(Debug)]
enum ReadError { Empty, Parse(ParseIntError) }
fn read(text: &str) -> Result<i32, ReadError> {
    if text.is_empty() { return Err(ReadError::Empty); }
    text.parse::<i32>().map_err(ReadError::Parse)
}
fn main() {
    match read("abc") {
        Ok(value) => println!("value={value}"),
        Err(ReadError::Empty) => println!("empty input"),
        Err(ReadError::Parse(error)) => println!("parse kind={:?}", error.kind()),
    }
}
