mod fixture;
use std::{fs,io,path::Path};
fn remove_one(path:&Path)->io::Result<()>{fs::remove_dir(path)}
fn demo(root:&Path)->io::Result<()>{
    let folder=root.join("cleanup");fs::create_dir(&folder)?;
    let report=folder.join("report.txt");fs::write(&report,b"data")?;
    println!("non_empty={:?}",remove_one(&folder).map_err(|e|e.kind()));
    println!("still_there={}",folder.try_exists()?);
    fs::remove_file(&report)?;
    println!("after_cleanup={:?}",remove_one(&folder).map_err(|e|e.kind()));
    Ok(())
}
fn main()->io::Result<()>{fixture::run(demo)}
