mod fixture;
use std::fs::File;
use std::io::{self, Read, Seek, SeekFrom};

fn tail(file: &mut File, max: usize) -> io::Result<Vec<u8>> {
    let len = file.metadata()?.len();
    let start = len.saturating_sub(max as u64);
    file.seek(SeekFrom::Start(start))?;
    let mut bytes = Vec::new();
    file.read_to_end(&mut bytes)?;
    Ok(bytes)
}

fn demo(root:&std::path::Path)->io::Result<()> {
    for (name, data, max) in [("short.log", b"abc".as_slice(), 8), ("long.log", b"0123456789".as_slice(), 4)] {
        let path=root.join(name);
        std::fs::write(&path,data)?;
        let mut file = File::open(&path)?;
        match tail(&mut file, max) {
            Ok(bytes) => println!("{name}={:?}", String::from_utf8(bytes).unwrap()),
            Err(error) => println!("{name}=err:{:?}", error.kind()),
        }
        std::fs::remove_file(&path)?;
    }
    Ok(())
}
fn main()->io::Result<()>{fixture::run(demo)}
