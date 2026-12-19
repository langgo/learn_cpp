mod fixture;
use std::{fs::File, io::{self, Read}};

fn read_byte(file: &mut File) -> io::Result<char> {
    let mut bytes = [0];
    file.read_exact(&mut bytes)?;
    Ok(char::from(bytes[0]))
}

fn demo(root:&std::path::Path) -> io::Result<()> {
    std::fs::write(root.join("input.txt"), b"ABCDEF")?;
    let mut first = File::open(root.join("input.txt"))?;
    let mut copy = first.try_clone()?;
    let mut separate = File::open(root.join("input.txt"))?;

    println!("first={}", read_byte(&mut first)?);
    println!("copy={}", read_byte(&mut copy)?);
    println!("separate={}", read_byte(&mut separate)?);

    drop(first);
    println!("copy after={}", read_byte(&mut copy)?);

    Ok(())
}
fn main()->io::Result<()>{fixture::run(demo)}
