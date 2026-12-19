use std::io::{self, Write};
#[derive(Default)]
struct Probe { calls: usize }
impl Write for Probe {
    fn write(&mut self, _: &[u8]) -> io::Result<usize> { self.calls += 1; Ok(0) }
    fn flush(&mut self) -> io::Result<()> { Ok(()) }
}
fn main() {
    let mut probe = Probe::default();
    let empty = probe.write_all(b"");
    println!("empty_ok={} calls={}", empty.is_ok(), probe.calls);
    let other = probe.write_all(b"A");
    println!("other={:?} calls={}", other.map_err(|e| e.kind()), probe.calls);
}
