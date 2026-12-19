mod managed;
mod fixture;
use std::{io::{self,Read},path::Path,process::{Command,Stdio}};
fn demo(root:&Path)->io::Result<()>{
    let exe=std::env::current_exe()?;
    let normal=managed::invoke(Command::new(&exe).arg("exit-three"))?;
    println!("success={} code={:?}",normal.status.success(),normal.status.code());
    let signal=true;
    let output=if signal{
        let child=Command::new(&exe).arg("wait-byte").stdin(Stdio::piped()).stdout(Stdio::piped()).stderr(Stdio::piped()).spawn()?;
        managed::cancel(child)?
    }else{managed::invoke(Command::new(&exe).arg("exit-zero"))?};
    println!("success={} code={:?}",output.status.success(),output.status.code());
    let failed=Command::new(root.join("not-created-program")).spawn();
    println!("spawn_err={}",failed.is_err());Ok(())
}
fn main()->std::process::ExitCode{
    match std::env::args().nth(1).as_deref(){
        Some("exit-three")=>return std::process::ExitCode::from(3),
        Some("exit-zero")=>return std::process::ExitCode::SUCCESS,
        Some("wait-byte")=>{let mut byte=[0];let result=std::io::stdin().read_exact(&mut byte);return if result.is_ok(){std::process::ExitCode::SUCCESS}else{std::process::ExitCode::FAILURE};}
        _=>{}
    }
    match fixture::run(demo){Ok(())=>std::process::ExitCode::SUCCESS,Err(e)=>{eprintln!("{e}");std::process::ExitCode::FAILURE}}
}
