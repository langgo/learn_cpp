mod fixture;
use std::{fs::File,io::{self,Read}};
#[cfg(unix)]
fn demo(root:&std::path::Path) -> io::Result<()> {
    use std::fs;

    fs::write(root.join("published.txt"), b"old")?;
    let mut held = File::open(root.join("published.txt"))?;
    fs::write(root.join("next.txt"), b"new")?;
    fs::rename(root.join("next.txt"), root.join("published.txt"))?;

    let mut previous = String::new();
    held.read_to_string(&mut previous)?;
    let current = fs::read_to_string(root.join("published.txt"))?;
    println!("held={previous} current={current}");
    Ok(())
}
#[cfg(unix)] fn main()->io::Result<()>{fixture::run(demo)}
#[cfg(not(unix))] fn main(){println!("requires Unix");}
