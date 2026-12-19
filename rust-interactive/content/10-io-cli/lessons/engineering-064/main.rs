use std::io::{BufRead, BufReader, Cursor, Read};

fn main() -> std::io::Result<()> {
    let mut reader = BufReader::with_capacity(3, Cursor::new(b"ABCDE"));
    let limit = 2;
    let used = {
        let block = reader.fill_buf()?;
        println!("peek={block:?}");
        block.len().min(limit)
    };
    reader.consume(used);
    println!("next={:?}", reader.fill_buf()?);

    let mut tail = Vec::new();
    reader.read_to_end(&mut tail)?;
    println!("tail={tail:?}");
    Ok(())
}
