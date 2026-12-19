use std::io::{BufWriter, Write};
fn main() -> std::io::Result<()> {
    let mut writer = BufWriter::with_capacity(16, Vec::new());
    writer.write_all(b"draft")?;
    let (mut sink, pending) = writer.into_parts();
    let pending = pending.unwrap();
    println!("sink={:?} pending={:?}", String::from_utf8_lossy(&sink), String::from_utf8_lossy(&pending));
    sink.write_all(&pending)?;
    println!("after={}", String::from_utf8_lossy(&sink));
    Ok(())
}
