mod fixture;
use std::{fs,io,path::Path};
fn prepare(path:&Path)->io::Result<()>{fs::create_dir_all(path)}
fn demo(root:&Path)->io::Result<()>{
    let data=root.join("data");fs::create_dir(&data)?;
    let note=data.join("notes.txt");fs::write(&note,"local")?;
    let output=data.join("reports/today");
    println!("prepare={} again={}",prepare(&output).is_ok(),prepare(&output).is_ok());
    println!("blocked={} kept={}",prepare(&note.join("child")).is_err(),fs::read_to_string(&note)?=="local");
    Ok(())
}
fn main()->io::Result<()>{fixture::run(demo)}
