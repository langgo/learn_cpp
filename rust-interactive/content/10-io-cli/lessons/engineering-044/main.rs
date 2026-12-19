use std::io::{BufRead, Cursor};
fn main() -> std::io::Result<()> {
    let mut input = Cursor::new("中\nA\n".as_bytes());
    let mut line = String::new();
    let first = input.read_line(&mut line)?;
    println!("first={first} {:?}", line);
    line.clear();
    let second = input.read_line(&mut line)?;
    println!("second={second} {:?}", line);
    let end = input.read_line(&mut line)?;
    println!("eof={end}");

    Ok(())
}
