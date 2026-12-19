mod fixture;
use std::{fs,io,path::Path};
fn remove_if_present(path:&Path)->io::Result<()>{
    match fs::remove_file(path){Err(e) if e.kind()==io::ErrorKind::NotFound=>Ok(()),result=>result}
}
fn demo(root:&Path)->io::Result<()>{
    let note=root.join("note.txt");fs::write(&note,"owned")?;
    remove_if_present(&note)?;
    println!("again ok={}",remove_if_present(&note).is_ok());
    println!("directory error={} exists={}",remove_if_present(root).is_err(),root.is_dir());
    Ok(())
}
fn main()->io::Result<()>{fixture::run(demo)}
