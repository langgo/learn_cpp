use std::io::{self, BufWriter, Cursor, Write};

#[derive(Default)]
struct Sink {
    fail_once: bool,
    fail_flush: bool,
    file: Cursor<Vec<u8>>,
    flushes: usize,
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
        self.flushes += 1;
        if self.fail_flush {
            return Err(io::ErrorKind::BrokenPipe.into());
        }
        Ok(())
    }
}

fn copy_errors() -> io::Result<()> {
    let cases = [
        ("write", Sink { fail_once: true, ..Sink::default() }),
        ("flush", Sink { fail_flush: true, ..Sink::default() }),
    ];
    for (stage, sink) in cases {
        let mut output = BufWriter::with_capacity(16, sink);
        let copied = io::copy(&mut &b"row"[..], &mut output)?;
        let before = (output.buffer().len(), output.get_ref().file.get_ref().len());
        let error = output.flush().unwrap_err();
        let after = (output.buffer().len(), output.get_ref().file.get_ref().len());
        println!("copy/{stage} copied={copied} before={before:?} error={:?} after={after:?} flushes={}",
            error.kind(), output.get_ref().flushes);
    }
    Ok(())
}

fn main()->io::Result<()>{copy_errors()}
