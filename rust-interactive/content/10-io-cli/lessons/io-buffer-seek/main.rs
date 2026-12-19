use std::io::{self, BufWriter, Cursor, Seek, SeekFrom, Write};

#[derive(Default)]
struct Sink {
    fail_once: bool,
    fail_flush: bool,
    file: Cursor<Vec<u8>>,
    seek_calls: usize,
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
        if self.fail_flush {
            return Err(io::ErrorKind::BrokenPipe.into());
        }
        Ok(())
    }
}

impl Seek for Sink {
    fn seek(&mut self, position: SeekFrom) -> io::Result<u64> {
        self.seek_calls += 1;
        self.file.seek(position)
    }
}

fn patch_header(out: &mut BufWriter<Sink>) -> io::Result<()> {
    out.seek(SeekFrom::Start(0))?;
    out.write_all(b"003")?;
    out.flush()
}

fn main()->io::Result<()>{
    let report_sink = Sink { fail_once: true, ..Sink::default() };
    let mut report = BufWriter::with_capacity(16, report_sink);
    report.write_all(b"___abc")?;
    let failed = patch_header(&mut report).is_err();
    println!("seek_failed={failed} seek_calls={}", report.get_ref().seek_calls);
    patch_header(&mut report)?;
    let sink = report.get_ref();
    let complete = std::str::from_utf8(sink.file.get_ref()).unwrap();
    println!("report={complete} seek_calls={}", sink.seek_calls);

    Ok(())
}
