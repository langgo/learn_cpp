use std::io::{BufRead,BufReader,Cursor,Read,Seek,SeekFrom};
fn main()->std::io::Result<()>{
    let _ = SeekFrom::Current(0);
    let mut buffered = BufReader::with_capacity(4, Cursor::new(b"abcdef"));
    buffered.fill_buf()?;
    let mut head = [0; 2];
    buffered.read_exact(&mut head)?;
    let logical = buffered.stream_position()?;
    let physical = buffered.get_ref().position();
    println!("logical={logical} physical={physical} unread={}", buffered.buffer().len());
    buffered.seek(SeekFrom::Current(0))?;
    let mut inner = buffered.into_inner();
    let mut tail = String::new();
    inner.read_to_string(&mut tail)?;
    println!("tail={tail}");
    Ok(())
}
