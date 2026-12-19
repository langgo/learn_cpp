mod fixture;
#[cfg(unix)]
fn demo(root:&std::path::Path)->std::io::Result<()>{
    use std::{fs,os::unix::fs::symlink};
    let note=root.join("notes.txt");fs::write(&note,"local")?;
    let live=root.join("live");let dangling=root.join("dangling");
    symlink("notes.txt",&live)?;symlink("absent.txt",&dangling)?;
    println!("live={} file={}",fs::symlink_metadata(&live)?.is_symlink(),fs::metadata(&live)?.is_file());
    let error=fs::metadata(&dangling).unwrap_err();
    println!("dangling={} target={:?}",fs::symlink_metadata(&dangling)?.is_symlink(),error.kind());
    let invalid=fs::symlink_metadata(note.join("child")).unwrap_err();
    println!("invalid parent={:?}",invalid.kind());
    for entry in fs::read_dir(root)?{
        let entry=entry?;
        if entry.file_name()=="live"{println!("link_entry_file={} link_target_file={}",entry.file_type()?.is_file(),entry.path().is_file());}
    }
    Ok(())
}
#[cfg(unix)] fn main()->std::io::Result<()>{fixture::run(demo)}
#[cfg(not(unix))] fn main(){println!("requires Unix");}
