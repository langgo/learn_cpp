mod managed;
mod fixture;
use std::{fs,io::{self,Read,Write},path::Path,process::{Command,Stdio}};
fn demo(root:&Path)->io::Result<()>{
    let marker=root.join("marker.txt");let cancel=false;
    let mut child=Command::new(std::env::current_exe()?).arg("wait-permission").arg(&marker)
        .stdin(Stdio::piped()).stdout(Stdio::piped()).stderr(Stdio::piped()).spawn()?;
    let output=if cancel{managed::cancel(child)?}else{
        let result=(||->io::Result<()>{let mut permit=child.stdin.take().expect("piped");permit.write_all(b"G")})();
        if let Err(error)=result{let cleanup=managed::cancel(child);if let Err(e)=cleanup{eprintln!("child cleanup: {e}");}return Err(error);}
        managed::finish(child)?
    };
    let written=marker.try_exists()?;
    assert_eq!(written,!cancel);assert_eq!(output.status.success(),!cancel);
    println!("cancelled={cancel} marker={written} reaped=true");Ok(())
}
fn main()->io::Result<()>{
    if std::env::args_os().nth(1).as_deref()==Some(std::ffi::OsStr::new("wait-permission")){
        let marker=std::env::args_os().nth(2).expect("controlled marker");let mut permit=[0];
        std::io::stdin().read_exact(&mut permit)?;
        if permit!=*b"G"{return Err(io::Error::new(io::ErrorKind::InvalidInput,"invalid permit"));}
        fs::write(marker,"done")?;return Ok(());
    }
    fixture::run(demo)
}
