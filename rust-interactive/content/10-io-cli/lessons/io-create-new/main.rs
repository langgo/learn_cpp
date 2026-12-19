mod fixture;
use std::{fs::File,io::{self,Write},path::Path};
fn demo(root:&Path)->io::Result<()>{
    File::create(root.join("notes.txt"))?.write_all(b"new+tail")?;
    let same_name = File::create_new(root.join("notes.txt")).unwrap_err();
    println!("same name={:?} stored={}", same_name.kind(), std::fs::read_to_string(root.join("notes.txt"))?);
    File::create_new(root.join("first.txt"))?.write_all(b"saved")?;
    println!("first.txt={}", std::fs::read_to_string(root.join("first.txt"))?);
    let missing_parent = File::create_new(root.join("missing/report.txt")).unwrap_err();
    println!("missing parent={:?}", missing_parent.kind());

    Ok(())
}
fn main()->io::Result<()>{fixture::run(demo)}
