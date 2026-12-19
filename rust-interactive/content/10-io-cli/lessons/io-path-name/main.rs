use std::{ffi::OsStr,path::Path};
fn main(){
    let _ = OsStr::new("");
    for name in ["report.txt", ".hidden", "./report.txt", "report.txt/", "old/report.txt", ".."] {
        let plain = Path::new(name).file_name() == Some(OsStr::new(name));
        println!("name={name:?} single={plain}");
    }

}
