mod managed;
use std::{io,process::{Command,ExitCode}};
struct Guard;
impl Drop for Guard{fn drop(&mut self){eprintln!("dropped");}}
fn parent(invalid:u8)->io::Result<()>{
    let executable=std::env::current_exe()?;
    for (args,code) in [(vec![],2),(vec!["ready"],0),(vec!["bad"],invalid),(vec!["a","b"],2)]{
        let output=managed::invoke(Command::new(&executable).arg("child").arg(invalid.to_string()).args(&args))?;
        assert_eq!(output.status.code(),Some(i32::from(code)));
        let stdout=String::from_utf8(output.stdout).map_err(|e|io::Error::new(io::ErrorKind::InvalidData,e))?;
        let stderr=String::from_utf8(output.stderr).map_err(|e|io::Error::new(io::ErrorKind::InvalidData,e))?;
        println!("args={args:?} code={code} success={} stdout={stdout:?} stderr={stderr:?}",output.status.success());
    }
    Ok(())
}
fn main()->ExitCode{
    let invalid_code:u8=3;
    let mut input=std::env::args().skip(1);
    if input.next().as_deref()==Some("child"){
        let _guard=Guard;
        let invalid:u8=input.next().expect("controlled code").parse().expect("u8");
        let args:Vec<_>=input.collect();
        return match args.as_slice(){
            []=>{eprintln!("missing argument");ExitCode::from(2)}
            [one] if one=="ready"=>{println!("accepted ready");ExitCode::SUCCESS}
            [one]=>{eprintln!("invalid {one}");ExitCode::from(invalid)}
            _=>{eprintln!("too many arguments");ExitCode::from(2)}
        };
    }
    match parent(invalid_code){Ok(())=>ExitCode::SUCCESS,Err(e)=>{eprintln!("{e}");ExitCode::FAILURE}}
}
