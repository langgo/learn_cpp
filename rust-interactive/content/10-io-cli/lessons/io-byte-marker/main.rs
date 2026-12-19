use std::io::{self,BufRead,Cursor};
fn body_after_marker(mut reader: impl BufRead) -> io::Result<Option<String>> {
    let mut prefix = Vec::new();
    reader.read_until(0, &mut prefix)?;
    if prefix.last() != Some(&0) {
        return Err(io::ErrorKind::InvalidData.into());
    }
    reader.lines().next().transpose()
}

fn main(){
    for input in [b"\xfftag\0ready\r\nextra".as_slice(), b"\xfftag", b"\0", b"\0\n"] {
        let body = body_after_marker(Cursor::new(input)).map_err(|error| error.kind());
        println!("body={body:?}");
    }
}
