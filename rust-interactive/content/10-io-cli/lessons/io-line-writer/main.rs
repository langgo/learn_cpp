use std::io::{self,LineWriter,Write};
fn main()->io::Result<()>{
    let mut progress = LineWriter::new(Vec::new());
    progress.write_all(b"start")?;
    println!("first={:?}", std::str::from_utf8(progress.get_ref()).unwrap());
    progress.write_all(b"\nnext")?;
    println!("line={:?}", std::str::from_utf8(progress.get_ref()).unwrap());
    progress.flush()?;
    println!("final={:?}", std::str::from_utf8(progress.get_ref()).unwrap());
    Ok(())
}
