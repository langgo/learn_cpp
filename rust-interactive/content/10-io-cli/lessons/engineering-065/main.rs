use std::io::{Cursor, Read};

fn main() -> std::io::Result<()> {
    let mut first = Cursor::new(b"ab");
    let second = &b"CD"[..];
    {
        let mut joined = first.by_ref().chain(second);
        let mut head = [0; 3];
        joined.read_exact(&mut head)?;
        println!("head={head:?}");

        let mut tail = String::new();
        joined.read_to_string(&mut tail)?;
        println!("tail={tail:?}");
    }
    println!("first_position={}", first.position());
    Ok(())
}
