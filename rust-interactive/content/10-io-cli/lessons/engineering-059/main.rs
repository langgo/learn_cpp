use std::io::{self,Cursor,Read};
fn marker(mut input: impl Read) -> io::Result<[u8; 2]> {
    let mut bytes = [0; 2];
    input.read_exact(&mut bytes)?;
    Ok(bytes)
}

struct OneByte<'a>(&'a [u8]);

impl Read for OneByte<'_> {
    fn read(&mut self, out: &mut [u8]) -> io::Result<usize> {
        let limit = out.len().min(1);
        self.0.read(&mut out[..limit])
    }
}

fn main() -> io::Result<()> {
    let text = b"ABCD".to_vec();
    println!("slice={:?}", marker(text.as_slice())?);

    let mut cursor = Cursor::new(b"WXYZ");
    for _ in 0..3 {
        println!("cursor={:?}", marker(&mut cursor).map_err(|error| error.kind()));
    }
    println!("short reads={:?}", marker(OneByte(b"ab"))?);
    Ok(())
}
