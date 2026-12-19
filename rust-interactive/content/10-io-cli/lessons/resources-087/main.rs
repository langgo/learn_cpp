use std::io::{self, BufWriter, Write};

#[derive(Default)]
struct Sink {
    calls: Vec<String>,
}

impl Write for Sink {
    fn write(&mut self, buf: &[u8]) -> io::Result<usize> {
        self.calls.push(format!("write({})", String::from_utf8_lossy(buf)));
        Ok(buf.len())
    }
    fn flush(&mut self) -> io::Result<()> {
        self.calls.push(String::from("flush"));
        Ok(())
    }
}

fn main() -> io::Result<()> {
    let mut w = BufWriter::with_capacity(8, Sink::default());
    w.write_all(b"ab")?;
    w.write_all(b"0123456789")?;
    let sink = w.into_inner().map_err(|e| e.into_error())?;
    println!("small then big = {:?}", sink.calls);

    let mut w2 = BufWriter::with_capacity(8, Sink::default());
    w2.write_all(b"ab")?;
    w2.write_all(b"cd")?;
    let sink2 = w2.into_inner().map_err(|e| e.into_error())?;
    println!("small then small = {:?}", sink2.calls);
    Ok(())
}
