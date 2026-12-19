mod fixture;
use std::{fs::{self, OpenOptions}, io::Write};
fn demo(root:&std::path::Path) -> std::io::Result<()> {
    fs::write(root.join("note.txt"), "ABCDEF")?;
    let invalid = OpenOptions::new().read(true).truncate(true).open(root.join("note.txt"));
    println!("read_only_rejected={}", invalid.is_err());
    let mut file = OpenOptions::new().write(true).truncate(true).open(root.join("note.txt"))?;
    file.write_all(b"xy")?;
    drop(file);
    println!("content={}", fs::read_to_string(root.join("note.txt"))?);
    Ok(())
}
fn main()->std::io::Result<()>{fixture::run(demo)}
