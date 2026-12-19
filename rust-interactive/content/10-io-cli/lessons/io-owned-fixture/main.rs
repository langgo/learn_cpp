mod fixture;
use std::{fs,io,path::Path};
fn demo(root:&Path)->io::Result<()>{
    let report=root.join("report.txt");
    fs::write(&report,"owned")?;
    println!("report={}",fs::read_to_string(&report)?);
    println!("missing={}",!root.join("missing.txt").try_exists()?);
    Ok(())
}
fn main()->io::Result<()>{fixture::run(demo)}
