mod fixture;
use std::fs::{self, OpenOptions};
use std::io::{Read, Seek, SeekFrom, Write};

fn demo(root:&std::path::Path) -> std::io::Result<()> {
    fs::write(root.join("append.txt"), b"AB")?;
    let mut file = OpenOptions::new()
        .read(true)
        .write(true)
        .append(true)
        .open(root.join("append.txt"))?;

    file.seek(SeekFrom::Start(0))?;
    let mut first = [0; 1];
    file.read_exact(&mut first)?;
    let saved = file.stream_position()?;
    file.write_all(b"X")?;
    println!("whole={:?}", fs::read_to_string(root.join("append.txt"))?);

    file.seek(SeekFrom::Start(saved))?;
    let mut tail = String::new();
    file.read_to_string(&mut tail)?;
    println!("saved={saved} tail={tail:?}");
    Ok(())
}
fn main()->std::io::Result<()>{fixture::run(demo)}
