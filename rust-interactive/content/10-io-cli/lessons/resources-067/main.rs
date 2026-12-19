use std::io::{self, Read};

struct Flaky {
    first: bool,
    data: &'static [u8],
}

impl Read for Flaky {
    fn read(&mut self, buf: &mut [u8]) -> io::Result<usize> {
        if self.first {
            self.first = false;
            return Err(io::ErrorKind::Interrupted.into());
        }
        if self.data.is_empty() {
            return Ok(0);
        }
        let n = self.data.len().min(buf.len());
        buf[..n].copy_from_slice(&self.data[..n]);
        self.data = &self.data[n..];
        Ok(n)
    }
}

fn main() -> io::Result<()> {
    let mut direct = Flaky { first: true, data: b"abc" };
    let mut one = [0u8; 8];
    match direct.read(&mut one) {
        Ok(n) => println!("direct=ok:{n}"),
        Err(error) => println!("direct=err:{:?}", error.kind()),
    }

    let mut all = Flaky { first: true, data: b"abc" };
    let mut bytes = Vec::new();
    let count = all.read_to_end(&mut bytes)?;
    println!("read_to_end=ok:{count}:{}", String::from_utf8(bytes).unwrap());
    Ok(())
}
