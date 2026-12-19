mod fixture;
use std::{fs,io,path::Path};
fn demo(root:&Path)->io::Result<()>{
    let file=root.join("report.txt");fs::write(&file,"x")?;
    let absent=root.join("missing");
    let _ = &absent;
    println!("missing_is_err={}",fs::read_dir(&absent).is_err());
    println!("file_is_err={}",fs::read_dir(&file).is_err());
    fs::create_dir(root.join("nested"))?;fs::write(root.join("nested/child.txt"),"child")?;
    let mut names=Vec::new();
    for entry in fs::read_dir(root)?{names.push(entry?.file_name());}
    names.sort();println!("direct={names:?}");
    Ok(())
}
fn main()->io::Result<()>{fixture::run(demo)}
