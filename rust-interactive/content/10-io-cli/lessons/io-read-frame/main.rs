use std::io::{self,Read};
fn next_marker(input: &mut impl Read) -> io::Result<Option<[u8; 2]>> {
    let mut bytes = [0; 2];
    loop {
        match input.read(&mut bytes[..1]) {
            Ok(0) => return Ok(None),
            Ok(_) => break,
            Err(error) if error.kind() == io::ErrorKind::Interrupted => continue,
            Err(error) => return Err(error),
        }
    }
    input.read_exact(&mut bytes[1..])?;
    Ok(Some(bytes))
}

struct OneByte<'a>(&'a [u8]);

impl Read for OneByte<'_> {
    fn read(&mut self, out: &mut [u8]) -> io::Result<usize> {
        let limit = out.len().min(1);
        self.0.read(&mut out[..limit])
    }
}

fn main(){
    for data in [b"ab".as_slice(),b"a",b""]{
        let result=next_marker(&mut OneByte(data));
        println!("frame={:?}",result.map_err(|error|error.kind()));
    }
}
