use std::io::{Cursor, Seek, SeekFrom, Write};

fn main() -> std::io::Result<()> {
    let mut grow = Cursor::new(vec![7_u8, 8]);
    grow.seek(SeekFrom::Start(4))?;
    grow.write_all(&[9])?;
    println!("grow={:?} pos={}", grow.get_ref(), grow.position());

    let mut bytes = [7_u8, 8];
    let mut fixed = Cursor::new(&mut bytes[..]);
    fixed.seek(SeekFrom::Start(4))?;
    let result = fixed.write_all(&[9]).map_err(|e| e.kind());
    println!("fixed={:?} pos={} result={result:?}", fixed.get_ref(), fixed.position());

    fixed.seek(SeekFrom::Start(1))?;
    fixed.write_all(&[3])?;
    println!("inside={:?} pos={}", fixed.get_ref(), fixed.position());
    Ok(())
}
