mod fixture;
use std::{fs::{File,OpenOptions},io::{self,Write}};
fn demo(root:&std::path::Path) -> std::io::Result<()> {
    File::create(root.join("notes.txt"))?.write_all(b"old")?;
    File::create(root.join("notes.txt"))?.write_all(b"new")?;
    let missing = OpenOptions::new().append(true).open(root.join("fresh.txt"));
    match missing {
        Err(error) => println!("without create={:?}", error.kind()),
        Ok(_) => panic!("此处尚未创建 fresh.txt"),
    }
    for name in ["notes.txt", "fresh.txt"] {
        let path=root.join(name);
        let mut file = OpenOptions::new().create(true).append(true).open(&path)?;
        file.write_all(b"+tail")?;
        println!("{name}={}", std::fs::read_to_string(&path)?);
    }
    Ok(())
}
fn main()->io::Result<()>{fixture::run(demo)}
