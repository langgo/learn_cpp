mod managed;
use std::{io::{self,Read,Write},process::{Command,Stdio}};
fn main()->io::Result<()>{
    if std::env::args().nth(1).as_deref()==Some("echo-stdin"){
        let mut text=String::new();std::io::stdin().read_to_string(&mut text)?;print!("{text}");return Ok(());
    }
    let exe=std::env::current_exe()?;
    let empty=managed::invoke(Command::new(&exe).arg("echo-stdin"))?;
    let mut child=Command::new(&exe).arg("echo-stdin").stdin(Stdio::piped()).stdout(Stdio::piped()).stderr(Stdio::piped()).spawn()?;
    let result=(||->io::Result<()>{let mut input=child.stdin.take().expect("piped stdin");input.write_all("中".as_bytes())})();
    if let Err(error)=result{let cleanup=managed::cancel(child);if let Err(e)=cleanup{eprintln!("child cleanup: {e}");}return Err(error);}
    let piped=managed::finish(child)?;
    assert!(empty.status.success()&&piped.status.success());
    println!("default={:?} piped={:?}",String::from_utf8(empty.stdout).unwrap(),String::from_utf8(piped.stdout).unwrap());
    let mut held=Command::new(&exe).arg("echo-stdin").stdin(Stdio::piped()).stdout(Stdio::piped()).stderr(Stdio::piped()).spawn()?;
    let result=held.stdin.as_mut().expect("piped stdin").write_all("班".as_bytes());
    if let Err(error)=result{let cleanup=managed::cancel(held);if let Err(e)=cleanup{eprintln!("child cleanup: {e}");}return Err(error);}
    drop(held.stdin.take());
    let output=managed::finish(held)?;assert!(output.status.success());println!("held={:?}",String::from_utf8(output.stdout).unwrap());Ok(())
}
