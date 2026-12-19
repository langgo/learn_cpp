mod fixture;
use std::{fs, io, path::Path};
use std::os::unix::fs::symlink;
fn demo(root:&Path) -> io::Result<()> {
    let parent = root.join("example-links");
    fs::create_dir(&parent)?;
    fs::write(root.join("example-report.txt"), "CWD-FILE")?;
    fs::write(parent.join("example-report.txt"), "LINK-TARGET")?;
    let link = parent.join("current");
    symlink("example-report.txt", &link)?;
    let target = fs::read_link(&link)?;
    println!("target={}", target.display());
    println!("raw={}", fs::read_to_string(root.join(&target))?);
    println!("resolved={}", fs::read_to_string(parent.join(&target))?);
    Ok(())
}
fn main()->io::Result<()>{fixture::run(demo)}
