mod fixture;
use std::{fs,io,path::Path};
fn demo(root:&Path)->io::Result<()>{
    let valid=root.join("valid.txt");let invalid=root.join("invalid.txt");let absent=root.join("absent.txt");
    fs::write(&valid,"Rust")?;
    fs::write(&invalid,[0xff])?;
    println!("{}",fs::read_to_string(&valid)?);
    println!("missing={}",fs::read_to_string(&absent).is_err());
    println!("invalid={}",fs::read_to_string(&invalid).is_err());
    match fs::read_to_string(&absent){Ok(_)=>println!("missing valid"),Err(e)=>println!("missing kind={:?}",e.kind())}
    match fs::read_to_string(&invalid){Ok(_)=>println!("invalid valid"),Err(e)=>println!("invalid kind={:?}",e.kind())}
    Ok(())
}
fn main()->io::Result<()>{fixture::run(demo)}
