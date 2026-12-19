use std::io::{BufRead, Cursor};
fn main() {
    let bytes = b"a\n\xff\nb";
    let split: Vec<_> = Cursor::new(bytes).split(b'\n').collect::<Result<_, _>>().unwrap();
    println!("split={split:?}");
    let lines = Cursor::new(bytes).lines().collect::<Result<Vec<_>, _>>();
    match lines { Ok(values) => println!("lines={values:?}"), Err(error) => println!("lines_error={:?}", error.kind()) }
}
