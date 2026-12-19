use std::io::{self, BufWriter, Cursor, Write};

struct Sink {
    file: Cursor<Vec<u8>>,
    flushes: usize,
}

impl Write for Sink {
    fn write(&mut self, bytes: &[u8]) -> io::Result<usize> {
        self.file.write(bytes)
    }
    fn flush(&mut self) -> io::Result<()> {
        self.flushes += 1;
        Ok(())
    }
}

struct FailingFlush {
    flushes: usize,
}

impl Write for FailingFlush {
    fn write(&mut self, bytes: &[u8]) -> io::Result<usize> {
        Ok(bytes.len())
    }
    fn flush(&mut self) -> io::Result<()> {
        self.flushes += 1;
        Err(io::ErrorKind::BrokenPipe.into())
    }
}

fn main() -> io::Result<()> {
    let sink = Sink { file: Cursor::new(Vec::new()), flushes: 0 };
    let mut out = BufWriter::with_capacity(16, sink);
    out.write_all(b"row")?;
    println!("buffered={}", out.buffer().len());
    let mut sink = out.into_inner().map_err(|error| error.into_error())?;
    println!("delivered={} flushes={}", sink.file.get_ref().len(), sink.flushes);
    sink.flush()?;
    println!("after_flush={}", sink.flushes);

    let failing = FailingFlush { flushes: 0 };
    let mut buffered = BufWriter::with_capacity(16, failing);
    buffered.write_all(b"ok")?;
    let failing = buffered.into_inner().map_err(|error| error.into_error())?;
    println!("failing_flushes={}", failing.flushes);
    Ok(())
}
