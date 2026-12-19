mod managed;
use std::{io,process::Command};
fn main()->io::Result<()>{
    if std::env::args().nth(1).as_deref()==Some("echo-args"){
        let args:Vec<_>=std::env::args().skip(2).collect();println!("literal={args:?}");return Ok(());
    }
    let executable=std::env::current_exe()?;
    let output=managed::invoke(Command::new(&executable).arg("echo-args").args(["north gate","*","","--dry-run"]))?;
    assert!(output.status.success());
    print!("{}",String::from_utf8(output.stdout).map_err(|e|io::Error::new(io::ErrorKind::InvalidData,e))?);Ok(())
}
