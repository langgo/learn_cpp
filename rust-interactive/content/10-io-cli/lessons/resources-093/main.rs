use std::io::{self, Write};
struct Failing;
impl Write for Failing {
    fn write(&mut self, _buf: &[u8]) -> io::Result<usize> { Err(io::Error::new(io::ErrorKind::Other, "disk full")) }
    fn flush(&mut self) -> io::Result<()> { Err(io::Error::new(io::ErrorKind::Other, "disk full")) }
}
fn main() {
    let mut writer = io::BufWriter::with_capacity(16, Failing);
    writer.write_all(b"buffered").unwrap();
    println!("buffered");
    println!("flush_ok={}", writer.flush().is_ok());
}
