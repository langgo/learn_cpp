use std::num::ParseIntError;
#[derive(Debug)]
enum ReadError { Parse(ParseIntError) }
impl From<ParseIntError> for ReadError {
    fn from(error: ParseIntError) -> Self { Self::Parse(error) }
}
fn main() {
    let cause = "bad".parse::<i32>().expect_err("invalid integer");
    let error = ReadError::from(cause);
    match error {
        ReadError::Parse(inner) => println!("kind={:?}", inner.kind()),
    }
}
