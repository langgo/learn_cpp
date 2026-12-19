mod fixture;
#[cfg(unix)]
fn demo(root:&std::path::Path)->std::io::Result<()>{
    use std::fs;
    let archive=root.join("archive");let cleanup=root.join("cleanup");
    fs::create_dir(&archive)?;fs::create_dir(&cleanup)?;
    fs::write(archive.join("note.txt"),"kept")?;
    std::os::unix::fs::symlink("../archive",cleanup.join("link"))?;
    fs::remove_dir_all(&cleanup)?;
    println!("cleanup={} archive={}",cleanup.try_exists()?,archive.try_exists()?);
    println!("note={}",fs::read_to_string(archive.join("note.txt"))?);
    Ok(())
}
#[cfg(unix)] fn main()->std::io::Result<()>{fixture::run(demo)}
#[cfg(not(unix))] fn main(){println!("requires Unix");}
