mod fixture;
use std::{fs,io,path::Path};
fn demo(root:&Path)->io::Result<()>{
    let inbox=root.join("inbox");fs::create_dir(&inbox)?;
    fs::write(inbox.join("report.txt"),"incoming")?;
    for entry in fs::read_dir(&inbox)?{
        let entry=entry?;
        if entry.file_type()?.is_file(){
            let name=entry.file_name();
            let contents=fs::read_to_string(entry.path())?;
            println!("entry={} contents={contents}",name.to_string_lossy());
            println!("short_missing={}",!root.join(&name).try_exists()?);
        }
    }
    Ok(())
}
fn main()->io::Result<()>{fixture::run(demo)}
