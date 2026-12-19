mod fixture;
use std::{fs::{File,OpenOptions},io::{self,Read,Seek,SeekFrom,Write}};
fn read_byte(file: &mut File) -> io::Result<char> {
    let mut bytes = [0];
    file.read_exact(&mut bytes)?;
    Ok(char::from(bytes[0]))
}

fn demo(root:&std::path::Path)->io::Result<()>{
    std::fs::write(root.join("report.txt"), b"uvwxyz")?;
    let mut report = OpenOptions::new().read(true).write(true).open(root.join("report.txt"))?;
    let _ = read_byte(&mut report)?;
    report.set_len(3)?;
    println!("position after truncating={}", report.stream_position()?);
    let position = report.seek(SeekFrom::End(0))?;
    report.write_all(b"!")?;
    println!("write at={position}, report={}", std::fs::read_to_string(root.join("report.txt"))?);

    let mut read_only = File::open(root.join("report.txt"))?;
    println!("read-only write ok={}", read_only.write_all(b"#").is_ok());

    Ok(())
}
fn main()->io::Result<()>{fixture::run(demo)}
