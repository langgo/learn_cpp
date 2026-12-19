use std::io::{Cursor,Read,Write};
fn main()->std::io::Result<()>{
    let mut cursor=Cursor::new(b"abcdef".to_vec());
    println!("initial={}",cursor.position());
    cursor.write_all(b"XY")?;
    let mut head=[0;2];
    cursor.read_exact(&mut head)?;
    println!("head={head:?} position={}",cursor.position());
    let whole=cursor.into_inner();
    println!("whole={}",String::from_utf8(whole).unwrap());
    Ok(())
}
