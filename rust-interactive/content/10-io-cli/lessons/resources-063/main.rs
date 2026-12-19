use std::io::{self, BufWriter, Cursor, Write};

#[derive(Default)]
struct Sink {
    fail_once: bool,
    file: Cursor<Vec<u8>>,
}

impl Write for Sink {
    fn write(&mut self, bytes: &[u8]) -> io::Result<usize> {
        if self.fail_once {
            self.fail_once = false;
            return Err(io::ErrorKind::Other.into());
        }
        self.file.write(bytes)
    }

    fn flush(&mut self) -> io::Result<()> {
        Ok(())
    }
}

fn main() -> io::Result<()> {
    let sink = Sink { fail_once: true, ..Sink::default() };
    let mut out = BufWriter::with_capacity(16, sink);
    out.write_all(b"row\n")?;
    println!("buffered={}", out.buffer().len());

    let sink = match out.into_inner() {
        Ok(sink) => sink,
        Err(failure) => {
            println!("retry={:?}", failure.error().kind());
            failure.into_inner().into_inner().map_err(|again| again.into_error())?
        }
    };
    println!("delivered={}", sink.file.get_ref().len());

    Ok(())
}
