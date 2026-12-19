use std::io::{self, Cursor, Read, Write};
fn main() -> io::Result<()> {
    let mut cursor = Cursor::new(b"abcdef".to_vec());
    println!("initial={}", cursor.position());
    cursor.write_all(b"XY")?;
    let mut read = [0; 2];
    cursor.read_exact(&mut read)?;
    let position = cursor.position() as usize;
    let whole = cursor.into_inner();
    println!("read={read:?} position={position}");
    println!("whole={} tail={}", String::from_utf8_lossy(&whole), String::from_utf8_lossy(&whole[position..]));
    let mut probe = Cursor::new(b"ab".to_vec());
    probe.set_position(5);
    println!("set_position={} len={}", probe.position(), probe.get_ref().len());
    probe.get_mut().clear();
    println!("after_clear_position={} len={}", probe.position(), probe.get_ref().len());
    let failed = std::io::Seek::seek(&mut probe, std::io::SeekFrom::Start(0)).and_then(|_| std::io::Seek::seek(&mut probe, std::io::SeekFrom::Current(-1)));
    println!("negative_seek_error={}", failed.is_err());
    Ok(())
}
